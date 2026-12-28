#pragma once
#include "Modules/ModuleManager.h"

class FFloraEngineRuntimeModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};