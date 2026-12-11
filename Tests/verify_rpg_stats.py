"""Run with UE's PythonScript commandlet; creates transient components only."""
import json
import math
import pathlib
import random
import uuid

import unreal


def fresh():
    return unreal.new_object(unreal.RPGStatsComponent)


def close(actual, expected):
    assert math.isclose(actual, expected, rel_tol=1e-9, abs_tol=1e-6), (actual, expected)


def values(stats):
    return (stats.get_current_health(), stats.get_max_health(),
            stats.get_current_stamina(), stats.get_max_stamina(),
            stats.get_xp(), stats.get_max_xp(), stats.get_level())


def verify_persistence():
    source = fresh()
    source.increase_max_health(50.0)
    source.decrease_health(25.0)
    source.increase_max_stamina(25.0)
    source.decrease_stamina(40.0)
    source.increase_xp(400.0)
    expected = values(source)
    snapshot = source.get_stats_snapshot()
    # Snapshots are copies, not a second writable reference into the component.
    snapshot.set_editor_property("current_health", 50.0)
    assert values(source) == expected
    snapshot = source.get_stats_snapshot()

    target = fresh()
    resources, level_effects, death_effects = [], [], []
    target.on_health_changed.add_callable(lambda current, maximum: resources.append((current, maximum)))
    target.on_level_changed.add_callable(lambda old, new: level_effects.append((old, new)))
    target.on_death.add_callable(lambda: death_effects.append(True))
    assert target.restore_stats(snapshot)
    assert values(target) == expected and resources[-1] == (75.0, 150.0)
    assert level_effects == []  # Loading must not replay upgrade rewards/effects.

    # UE's property editor does not reliably apply NaN assignments to structs;
    # verify transported values explicitly rather than testing an unchanged copy.
    for field, value in [("max_health", 0.0), ("current_health", -1.0),
                         ("current_stamina", 1000.0), ("max_xp", float("inf")),
                         ("xp", 400.0), ("level", 0)]:
        bad = source.get_stats_snapshot()
        bad.set_editor_property(field, value)
        assert bad.get_editor_property(field) == value
        before, count = values(target), len(resources)
        accepted = target.restore_stats(bad)
        assert not accepted, (field, value, bad.get_editor_property(field), values(target))
        assert values(target) == before and len(resources) == count

    dead = source.get_stats_snapshot()
    dead.set_editor_property("current_health", 0.0)
    assert target.restore_stats(dead) and target.is_dead()
    assert death_effects == []

    library = unreal.RPGStatsSaveLibrary
    assert not library.save_stats(source, "save1")
    assert not library.load_stats(target, "save1")
    for name in ("", " ", "../escape", "folder/slot", "folder\\slot", " slot ", "C:slot"):
        assert not library.save_stats(source, name)
    assert not library.save_stats(source, "InvalidUser", -1)

    slot = "RPGStats_AutomatedTest_" + uuid.uuid4().hex
    future_slot = slot + "_Future"
    assert not unreal.GameplayStatics.does_save_game_exist(slot, 0)
    assert not unreal.GameplayStatics.does_save_game_exist(future_slot, 0)
    try:
        before = values(target)
        assert not library.load_stats(target, slot)
        assert values(target) == before
        assert library.save_stats(source, slot)
        assert unreal.GameplayStatics.does_save_game_exist(slot, 0)
        assert library.load_stats(target, slot)
        assert values(target) == expected
        source.decrease_health(10.0)
        assert library.save_stats(source, slot)  # Overwriting our own version is allowed.
        assert library.load_stats(target, slot) and values(target) == values(source)

        # Build a different-class fixture from the legacy SaveGame CLASS only;
        # never load, overwrite or migrate the player's existing save1 file.
        legacy_class = unreal.load_class(None, "/Game/Blueprint/BP_SaveGame.BP_SaveGame_C")
        assert legacy_class is not None
        foreign = unreal.new_object(legacy_class)
        assert unreal.GameplayStatics.save_game_to_slot(foreign, future_slot, 0)
        before = values(target)
        assert not library.load_stats(target, future_slot)
        assert values(target) == before
        assert not library.save_stats(source, future_slot)
        assert unreal.GameplayStatics.load_game_from_slot(future_slot, 0).get_class() == legacy_class
    finally:
        # Only these freshly generated test slots are ever removed.
        for name in (slot, future_slot):
            if unreal.GameplayStatics.does_save_game_exist(name, 0):
                assert unreal.GameplayStatics.delete_game_in_slot(name, 0)


def verify():
    stats = fresh()
    assert stats.get_current_health() == stats.get_max_health() == 100.0
    assert stats.get_current_stamina() == stats.get_max_stamina() == 100.0
    assert stats.get_xp() == 0.0 and stats.get_max_xp() == 100.0
    assert stats.get_level() == 1

    health_events, deaths = [], []
    stats.on_health_changed.add_callable(lambda current, maximum: health_events.append((current, maximum)))
    stats.on_death.add_callable(lambda: deaths.append(True))
    assert not stats.decrease_health(30.0)
    close(stats.get_current_health(), 70.0)
    stats.increase_health(50.0)
    close(stats.get_current_health(), 100.0)
    stats.increase_max_health(50.0)
    assert health_events[-1] == (100.0, 150.0)  # Maximum changes notify UI too.
    stats.increase_health(1e30)
    close(stats.get_current_health(), 150.0)
    assert stats.decrease_health(1000.0)
    assert stats.is_dead() and stats.get_current_health() == 0.0
    assert stats.decrease_health(10.0)
    assert len(deaths) == 1  # Repeated damage to a dead component is not another death.
    stats.increase_health(10.0)  # Healing can revive; character-level policy comes later.
    assert not stats.is_dead()
    stats.decrease_health(10.0)
    assert len(deaths) == 2

    stamina = fresh()
    depleted = []
    stamina.on_stamina_depleted.add_callable(lambda: depleted.append(True))
    assert not stamina.decrease_stamina(25.0)
    close(stamina.get_current_stamina(), 75.0)
    stamina.increase_stamina(100.0)
    close(stamina.get_current_stamina(), 100.0)
    stamina.increase_max_stamina(50.0)
    assert stamina.get_max_stamina() == 150.0 and stamina.get_current_stamina() == 100.0
    assert stamina.decrease_stamina(200.0)
    assert stamina.get_current_stamina() == 0.0
    assert stamina.decrease_stamina(1.0) and len(depleted) == 1
    stamina.increase_stamina(10.0)
    stamina.decrease_stamina(10.0)
    assert len(depleted) == 2

    xp = fresh()
    level_events, xp_events = [], []
    xp.on_level_changed.add_callable(lambda old, new: level_events.append((old, new)))
    xp.on_experience_changed.add_callable(lambda current, required: xp_events.append((current, required)))
    assert xp.increase_xp(90.0) == 0
    assert xp.increase_xp(30.0) == 1
    assert xp.get_level() == 2
    assert (xp.get_xp(), xp.get_max_xp()) == (20.0, 250.0)
    assert level_events == [(1, 2)] and xp_events[-1] == (20.0, 250.0)

    multi = fresh()
    transitions = []
    multi.on_level_changed.add_callable(lambda old, new: transitions.append((old, new)))
    assert multi.increase_xp(400.0) == 2
    assert (multi.get_level(), multi.get_xp(), multi.get_max_xp()) == (3, 50.0, 400.0)
    assert transitions == [(1, 3)]  # One event describing the complete award.
    exact = fresh()
    assert exact.increase_xp(350.0) == 2
    assert exact.get_xp() == 0.0
    fractional = fresh()
    fractional.increase_xp(90.5)
    fractional.increase_xp(30.25)
    close(fractional.get_xp(), 20.75)

    invalid = fresh()
    for value in (-1.0, 0.0, float("nan"), float("inf")):
        invalid.decrease_health(value)
        invalid.increase_health(value)
        invalid.increase_max_health(value)
        invalid.decrease_stamina(value)
        invalid.increase_stamina(value)
        invalid.increase_max_stamina(value)
        assert invalid.increase_xp(value) == 0
    assert invalid.get_current_health() == invalid.get_max_health() == 100.0
    assert invalid.get_current_stamina() == invalid.get_max_stamina() == 100.0
    assert invalid.get_xp() == 0.0 and invalid.get_level() == 1

    # Compare the accelerated XP calculation against a simple per-level model.
    rng = random.Random(2025)
    model_xp, model_threshold, model_level = 0.0, 100.0, 1
    random_stats = fresh()
    for _ in range(100):
        amount = rng.randrange(1, 10000) / 4.0
        model_xp += amount
        levels = 0
        while model_xp >= model_threshold:
            model_xp -= model_threshold
            model_threshold += 150.0
            model_level += 1
            levels += 1
        assert random_stats.increase_xp(amount) == levels
        assert random_stats.get_level() == model_level
        close(random_stats.get_xp(), model_xp)
        close(random_stats.get_max_xp(), model_threshold)

    huge = fresh()
    huge.increase_xp(1e30)  # Must finish quickly and not overflow the int32 level.
    assert huge.get_level() == 2147483647 and math.isfinite(huge.get_xp())
    assert huge.increase_xp(1.0) == 0

    verify_persistence()

    return {
        "passed": True,
        "groups": ["defaults", "health_and_death_events", "stamina_and_events",
                   "xp_carry", "multiple_levels", "exact_threshold", "fractional_xp",
                   "invalid_inputs", "100_awards_vs_reference", "extreme_award",
                   "snapshot_roundtrip", "snapshot_invalid_atomic_rejection",
                   "restore_without_gameplay_effects", "disk_save_load_roundtrip",
                   "missing_and_foreign_save_rejection", "legacy_save1_protection"],
        "existing_blueprints_attached": False,
    }


output = pathlib.Path(unreal.Paths.project_dir()) / "RecoveryTest/ModuleValidation/stats-test-result.json"
output.parent.mkdir(parents=True, exist_ok=True)
try:
    result = verify()
except Exception as error:
    output.write_text(json.dumps({"passed": False, "error": repr(error)}, indent=2), encoding="utf-8")
    raise
unreal.log("RPG_STATS_TEST_RESULT=" + json.dumps(result))
output.write_text(json.dumps(result, indent=2), encoding="utf-8")
