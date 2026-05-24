#include "ClaudeAIEditorModule.h"
#include "SClaudeChatWidget.h"
#include "ToolMenus.h"
#include "WorkspaceMenuStructure.h"
#include "WorkspaceMenuStructureModule.h"
#include "Framework/Docking/TabManager.h"
#include "Widgets/Docking/SDockTab.h"

#define LOCTEXT_NAMESPACE "FClaudeAIEditorModule"

static const FName ClaudeChatTabName("ClaudeChatTab");

void FClaudeAIEditorModule::StartupModule()
{
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		ClaudeChatTabName,
		FOnSpawnTab::CreateRaw(this, &FClaudeAIEditorModule::SpawnClaudeChatTab))
		.SetDisplayName(LOCTEXT("ClaudeChatTabTitle", "Claude AI Chat"))
		.SetTooltipText(LOCTEXT("ClaudeChatTabTooltip", "Open the Claude AI assistant chat window"))
		.SetGroup(WorkspaceMenu::GetMenuStructure().GetToolsCategory())
		.SetIcon(FSlateIcon(FEditorStyle::GetStyleSetName(), "Icons.Toolbar.Settings"));

	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FClaudeAIEditorModule::RegisterMenus));
}

void FClaudeAIEditorModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(ClaudeChatTabName);
}

void FClaudeAIEditorModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	// Add entry under Window menu
	UToolMenu* WindowMenu = UToolMenus::Get()->ExtendMenu("MainFrame.MainMenu.Window");
	FToolMenuSection& Section = WindowMenu->FindOrAddSection("WindowLocalTabSpawners");
	Section.AddMenuEntry(
		"ClaudeAIChat",
		LOCTEXT("ClaudeAIChatMenuEntry", "Claude AI Chat"),
		LOCTEXT("ClaudeAIChatMenuEntryTooltip", "Open the Claude AI assistant chat window"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateLambda([]()
		{
			FGlobalTabmanager::Get()->TryInvokeTab(FName("ClaudeChatTab"));
		}))
	);
}

TSharedRef<SDockTab> FClaudeAIEditorModule::SpawnClaudeChatTab(const FSpawnTabArgs& SpawnTabArgs)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SClaudeChatWidget)
		];
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FClaudeAIEditorModule, ClaudeAIEditor)
