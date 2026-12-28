#include "FloraEngineEditor.h"
#include "Framework/Docking/TabManager.h"
#include "ToolMenus.h"
#include "Styling/AppStyle.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateIcon.h"
#include "WorkspaceMenuStructure.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SVerticalBox.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "FloraEngineEditor"

namespace FloraEngineEditor
{
    static const FName TabName(TEXT("FloraEngine"));
}

void FFloraEngineEditorModule::StartupModule()
{
    FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
        FloraEngineEditor::TabName,
        FOnSpawnTab::CreateLambda([](const FSpawnTabArgs&)
        {
            return SNew(SDockTab)
                .TabRole(ETabRole::NomadTab)
                [
                    SNew(SBorder)
                    .Padding(16.0f)
                    [
                        SNew(SVerticalBox)
                        + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
                        [
                            SNew(STextBlock)
                            .Text(LOCTEXT("PanelTitle", "FloraEngine"))
                            .Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
                        ]
                        + SVerticalBox::Slot().AutoHeight()
                        [
                            SNew(STextBlock)
                            .Text(LOCTEXT("PanelStatus", "Vegetation authoring workspace. Runtime distribution foundation is available; species, package and simulation tools are being integrated."))
                            .AutoWrapText(true)
                        ]
                    ]
                ];
        }))
        .SetDisplayName(LOCTEXT("TabTitle", "FloraEngine"))
        .SetTooltipText(LOCTEXT("TabTooltip", "Open the FloraEngine vegetation workspace"))
        .SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.Details"))
        .SetGroup(WorkspaceMenu::GetMenuStructure().GetToolsCategory());

    UToolMenus::RegisterStartupCallback(
        FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FFloraEngineEditorModule::RegisterMenus));
}

void FFloraEngineEditorModule::ShutdownModule()
{
    UToolMenus::UnRegisterStartupCallback(this);
    UToolMenus::UnregisterOwner(this);
    FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(FloraEngineEditor::TabName);
}

void FFloraEngineEditorModule::RegisterMenus()
{
    FToolMenuOwnerScoped OwnerScoped(this);
    UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
    if (!Menu) return;

    FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
    Section.AddMenuEntry(
        "FloraEngine.OpenWorkspace",
        LOCTEXT("OpenWorkspace", "FloraEngine"),
        LOCTEXT("OpenWorkspaceTooltip", "Open the FloraEngine vegetation workspace"),
        FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.Details"),
        FUIAction(FExecuteAction::CreateRaw(this, &FFloraEngineEditorModule::OpenFloraWindow)));
}

void FFloraEngineEditorModule::OpenFloraWindow()
{
    FGlobalTabmanager::Get()->TryInvokeTab(FloraEngineEditor::TabName);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FFloraEngineEditorModule, FloraEngineEditor)