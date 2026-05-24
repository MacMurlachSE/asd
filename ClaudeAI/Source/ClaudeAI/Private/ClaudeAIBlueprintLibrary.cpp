#include "ClaudeAIBlueprintLibrary.h"

FClaudeMessage UClaudeAIBlueprintLibrary::MakeUserMessage(const FString& Content)
{
	FClaudeMessage Msg;
	Msg.Role = EClaudeRole::User;
	Msg.Content = Content;
	return Msg;
}

FClaudeMessage UClaudeAIBlueprintLibrary::MakeAssistantMessage(const FString& Content)
{
	FClaudeMessage Msg;
	Msg.Role = EClaudeRole::Assistant;
	Msg.Content = Content;
	return Msg;
}

bool UClaudeAIBlueprintLibrary::IsResponseSuccess(const FClaudeResponse& Response)
{
	return Response.bSuccess;
}

FString UClaudeAIBlueprintLibrary::GetResponseText(const FClaudeResponse& Response)
{
	return Response.Content;
}
