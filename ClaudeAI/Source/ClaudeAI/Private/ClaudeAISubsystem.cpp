#include "ClaudeAISubsystem.h"
#include "ClaudeAISettings.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

void UClaudeAISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UClaudeAISubsystem::Deinitialize()
{
	Super::Deinitialize();
}

// ---- Blueprint-facing API -----------------------------------------------

void UClaudeAISubsystem::SendMessage(const FString& UserMessage, const FString& SystemPrompt, const FOnClaudeResponse& OnResponse)
{
	SendMessageNative(UserMessage, SystemPrompt, [OnResponse](const FClaudeResponse& Response)
	{
		OnResponse.ExecuteIfBound(Response);
	});
}

void UClaudeAISubsystem::SendConversation(const TArray<FClaudeMessage>& Messages, const FString& SystemPrompt, const FOnClaudeResponse& OnResponse)
{
	SendConversationNative(Messages, SystemPrompt, [OnResponse](const FClaudeResponse& Response)
	{
		OnResponse.ExecuteIfBound(Response);
	});
}

// ---- Native API ----------------------------------------------------------

void UClaudeAISubsystem::SendMessageNative(const FString& UserMessage, const FString& SystemPrompt, FOnClaudeResponseNative OnResponse)
{
	FClaudeMessage Msg;
	Msg.Role = EClaudeRole::User;
	Msg.Content = UserMessage;
	SendConversationNative({ Msg }, SystemPrompt, MoveTemp(OnResponse));
}

void UClaudeAISubsystem::SendConversationNative(const TArray<FClaudeMessage>& Messages, const FString& SystemPrompt, FOnClaudeResponseNative OnResponse)
{
	const UClaudeAISettings* Settings = GetDefault<UClaudeAISettings>();

	TArray<TSharedPtr<FJsonValue>> MessagesArray;
	for (const FClaudeMessage& Msg : Messages)
	{
		TSharedPtr<FJsonObject> MsgObj = MakeShared<FJsonObject>();
		MsgObj->SetStringField(TEXT("role"), RoleToString(Msg.Role));
		MsgObj->SetStringField(TEXT("content"), Msg.Content);
		MessagesArray.Add(MakeShared<FJsonValueObject>(MsgObj));
	}

	TSharedRef<FJsonObject> Body = MakeShared<FJsonObject>();
	Body->SetStringField(TEXT("model"), Settings->Model);
	Body->SetNumberField(TEXT("max_tokens"), Settings->MaxTokens);
	Body->SetArrayField(TEXT("messages"), MessagesArray);

	if (!SystemPrompt.IsEmpty())
	{
		Body->SetStringField(TEXT("system"), SystemPrompt);
	}

	MakeRequest(Body, MoveTemp(OnResponse));
}

// ---- Internal ------------------------------------------------------------

void UClaudeAISubsystem::MakeRequest(const TSharedRef<FJsonObject>& RequestBody, FOnClaudeResponseNative OnResponse)
{
	const FString ApiKey = GetApiKey();
	if (ApiKey.IsEmpty())
	{
		FClaudeResponse ErrorResponse;
		ErrorResponse.bSuccess = false;
		ErrorResponse.ErrorMessage = TEXT("Claude AI API key is not set. Go to Project Settings → Plugins → Claude AI to enter your key.");
		OnResponse.ExecuteIfBound(ErrorResponse);
		return;
	}

	const UClaudeAISettings* Settings = GetDefault<UClaudeAISettings>();

	FString BodyString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&BodyString);
	FJsonSerializer::Serialize(RequestBody, Writer);

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> HttpRequest = FHttpModule::Get().CreateRequest();
	HttpRequest->SetURL(Settings->ApiEndpoint);
	HttpRequest->SetVerb(TEXT("POST"));
	HttpRequest->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	HttpRequest->SetHeader(TEXT("x-api-key"), ApiKey);
	HttpRequest->SetHeader(TEXT("anthropic-version"), Settings->AnthropicVersion);
	HttpRequest->SetContentAsString(BodyString);

	HttpRequest->OnProcessRequestComplete().BindUObject(
		this, &UClaudeAISubsystem::OnResponseReceived, MoveTemp(OnResponse));

	HttpRequest->ProcessRequest();
}

void UClaudeAISubsystem::OnResponseReceived(
	FHttpRequestPtr Request,
	FHttpResponsePtr Response,
	bool bWasSuccessful,
	FOnClaudeResponseNative OnResponse)
{
	FClaudeResponse Result;

	if (!bWasSuccessful || !Response.IsValid())
	{
		Result.ErrorMessage = TEXT("HTTP request failed. Check your network connection.");
		OnResponse.ExecuteIfBound(Result);
		return;
	}

	const int32 StatusCode = Response->GetResponseCode();
	const FString ResponseBody = Response->GetContentAsString();

	TSharedPtr<FJsonObject> JsonResponse;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseBody);

	if (!FJsonSerializer::Deserialize(Reader, JsonResponse) || !JsonResponse.IsValid())
	{
		Result.ErrorMessage = FString::Printf(TEXT("Failed to parse JSON response (HTTP %d)."), StatusCode);
		OnResponse.ExecuteIfBound(Result);
		return;
	}

	if (StatusCode != 200)
	{
		const TSharedPtr<FJsonObject>* ErrorObj = nullptr;
		if (JsonResponse->TryGetObjectField(TEXT("error"), ErrorObj))
		{
			FString ErrMsg;
			(*ErrorObj)->TryGetStringField(TEXT("message"), ErrMsg);
			Result.ErrorMessage = FString::Printf(TEXT("API error (HTTP %d): %s"), StatusCode, *ErrMsg);
		}
		else
		{
			Result.ErrorMessage = FString::Printf(TEXT("API error (HTTP %d): %s"), StatusCode, *ResponseBody);
		}
		OnResponse.ExecuteIfBound(Result);
		return;
	}

	// Parse usage
	const TSharedPtr<FJsonObject>* UsageObj = nullptr;
	if (JsonResponse->TryGetObjectField(TEXT("usage"), UsageObj))
	{
		(*UsageObj)->TryGetNumberField(TEXT("input_tokens"), Result.InputTokens);
		(*UsageObj)->TryGetNumberField(TEXT("output_tokens"), Result.OutputTokens);
	}

	// Parse content array — first text block
	const TArray<TSharedPtr<FJsonValue>>* ContentArray = nullptr;
	if (JsonResponse->TryGetArrayField(TEXT("content"), ContentArray))
	{
		for (const TSharedPtr<FJsonValue>& ContentValue : *ContentArray)
		{
			const TSharedPtr<FJsonObject>* ContentObj = nullptr;
			if (ContentValue->TryGetObject(ContentObj))
			{
				FString BlockType;
				(*ContentObj)->TryGetStringField(TEXT("type"), BlockType);
				if (BlockType == TEXT("text"))
				{
					(*ContentObj)->TryGetStringField(TEXT("text"), Result.Content);
					break;
				}
			}
		}
	}

	Result.bSuccess = true;
	OnResponse.ExecuteIfBound(Result);
}

FString UClaudeAISubsystem::GetApiKey() const
{
	// Check env var first so keys are never stored in source control
	const FString EnvKey = FPlatformMisc::GetEnvironmentVariable(TEXT("ANTHROPIC_API_KEY"));
	if (!EnvKey.IsEmpty())
	{
		return EnvKey;
	}
	return GetDefault<UClaudeAISettings>()->ApiKey;
}

FString UClaudeAISubsystem::RoleToString(EClaudeRole Role) const
{
	switch (Role)
	{
		case EClaudeRole::Assistant: return TEXT("assistant");
		default:                     return TEXT("user");
	}
}
