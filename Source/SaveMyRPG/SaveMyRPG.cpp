#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FSaveMyRPGModule : public FDefaultGameModuleImpl
{
public:
    virtual void StartupModule() override
    {
        FDefaultGameModuleImpl::StartupModule();
        UE_LOG(LogTemp, Display, TEXT("SaveMyRPG C++ module loaded."));
    }
};

IMPLEMENT_PRIMARY_GAME_MODULE(FSaveMyRPGModule, SaveMyRPG, "SaveMyRPG");
