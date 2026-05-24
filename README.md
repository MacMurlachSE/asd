# Claude AI — Unreal Engine Plugin

Integrates [Anthropic's Claude](https://www.anthropic.com) AI into Unreal Engine 5.

## Features

| Feature | Where |
|---|---|
| Send single or multi-turn prompts | C++ (`UClaudeAISubsystem`) |
| Blueprint nodes | `UClaudeAISubsystem`, `UClaudeAIBlueprintLibrary` |
| In-editor chat window | Window → **Claude AI Chat** |
| Project Settings panel | Project Settings → Plugins → **Claude AI** |

## Installation

1. Copy the `ClaudeAI/` folder into your project's `Plugins/` directory.
2. Regenerate project files (right-click `.uproject` → *Generate Visual Studio project files*).
3. Build and open the project in UE5.

## Configuration

### Option A — Environment variable (recommended, keeps key out of source control)

```bash
export ANTHROPIC_API_KEY=sk-ant-...
```

### Option B — Project Settings

1. Open **Project Settings → Plugins → Claude AI**.
2. Paste your Anthropic API key into the **API Key** field.

## Blueprint Usage

```
Get Game Instance → Get Subsystem (ClaudeAISubsystem)
    → Send Message (UserMessage="Hello!", SystemPrompt="")
        → On Response → Print String (Response.Content)
```

## C++ Usage

```cpp
// Obtain the subsystem
UClaudeAISubsystem* Claude = GetGameInstance()->GetSubsystem<UClaudeAISubsystem>();

// Single message
Claude->SendMessageNative(
    TEXT("What is an Actor in Unreal Engine?"),
    TEXT(""),           // optional system prompt
    FOnClaudeResponseNative::CreateLambda([](const FClaudeResponse& R)
    {
        if (R.bSuccess)
        {
            UE_LOG(LogTemp, Log, TEXT("Claude: %s"), *R.Content);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Claude error: %s"), *R.ErrorMessage);
        }
    })
);

// Multi-turn conversation
TArray<FClaudeMessage> History;
History.Add(UClaudeAIBlueprintLibrary::MakeUserMessage(TEXT("How do I spawn an Actor?")));
History.Add(UClaudeAIBlueprintLibrary::MakeAssistantMessage(TEXT("Use UWorld::SpawnActor<T>()...")));
History.Add(UClaudeAIBlueprintLibrary::MakeUserMessage(TEXT("Show me a full example.")));

Claude->SendConversationNative(History, TEXT(""), FOnClaudeResponseNative::CreateLambda(...));
```

## Quick Connection Test (no UE required)

```bash
ANTHROPIC_API_KEY=sk-ant-... python3 test_claude_connection.py
```

## Supported Models

Any Claude model ID works in Project Settings. Current Anthropic models:

| Model | ID |
|---|---|
| Claude Sonnet 4.6 | `claude-sonnet-4-6` |
| Claude Opus 4.7 | `claude-opus-4-7` |
| Claude Haiku 4.5 | `claude-haiku-4-5-20251001` |

## Security

- **Never commit your API key** to source control.
- Use the `ANTHROPIC_API_KEY` environment variable in CI/CD pipelines.
- The plugin reads the env var first; the Project Settings field is a fallback.
