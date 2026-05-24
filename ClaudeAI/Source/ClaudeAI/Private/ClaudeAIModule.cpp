#include "ClaudeAIModule.h"
#include "ClaudeAISettings.h"

#define LOCTEXT_NAMESPACE "FClaudeAIModule"

void FClaudeAIModule::StartupModule()
{
	// Register default settings so they appear in Project Settings → Plugins → Claude AI
	if (UClaudeAISettings* Settings = GetMutableDefault<UClaudeAISettings>())
	{
		Settings->SaveConfig();
	}
}

void FClaudeAIModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FClaudeAIModule, ClaudeAI)
