#include "VeilMailEditorModule.h"
#include "VeilMailTestEmailWidget.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "ToolMenus.h"

#define LOCTEXT_NAMESPACE "FVeilMailEditorModule"

void FVeilMailEditorModule::StartupModule()
{
    UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FVeilMailEditorModule::RegisterMenuExtension));
}

void FVeilMailEditorModule::ShutdownModule()
{
    UToolMenus::UnRegisterStartupCallback(this);
    UToolMenus::UnregisterOwner(this);
}

void FVeilMailEditorModule::RegisterMenuExtension()
{
    UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Tools");
    FToolMenuSection& Section = Menu->FindOrAddSection("VeilMail");

    Section.AddMenuEntry(
        "SendTestEmail",
        LOCTEXT("SendTestEmail", "VeilMail: Send Test Email"),
        LOCTEXT("SendTestEmailTooltip", "Open the VeilMail test email window"),
        FSlateIcon(),
        FUIAction(FExecuteAction::CreateLambda([]()
        {
            SVeilMailTestEmailWidget::OpenWindow();
        }))
    );
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FVeilMailEditorModule, VeilMailEditor)
