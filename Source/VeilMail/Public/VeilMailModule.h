#pragma once

#include "Modules/ModuleManager.h"

class FVeilMailModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
