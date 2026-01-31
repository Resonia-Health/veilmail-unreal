#pragma once

#include "Modules/ModuleManager.h"

class FVeilMailEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

private:
    void RegisterMenuExtension();
    TSharedPtr<class FUICommandList> CommandList;
};
