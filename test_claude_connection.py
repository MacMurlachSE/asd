#!/usr/bin/env python3
"""
Quick smoke-test for the Claude API connection used by the Unreal plugin.
Run:  ANTHROPIC_API_KEY=sk-ant-... python3 test_claude_connection.py
"""

import os
import json
import urllib.request
import urllib.error

API_ENDPOINT = "https://api.anthropic.com/v1/messages"
ANTHROPIC_VERSION = "2023-06-01"
MODEL = "claude-sonnet-4-6"


def send_message(api_key: str, user_text: str) -> dict:
    payload = {
        "model": MODEL,
        "max_tokens": 256,
        "system": "You are an Unreal Engine assistant. Keep answers short.",
        "messages": [{"role": "user", "content": user_text}],
    }

    data = json.dumps(payload).encode()
    req = urllib.request.Request(
        API_ENDPOINT,
        data=data,
        headers={
            "Content-Type": "application/json",
            "x-api-key": api_key,
            "anthropic-version": ANTHROPIC_VERSION,
        },
        method="POST",
    )

    with urllib.request.urlopen(req, timeout=30) as resp:
        return json.loads(resp.read())


def main():
    api_key = os.environ.get("ANTHROPIC_API_KEY", "")
    if not api_key:
        print("[ERROR] Set the ANTHROPIC_API_KEY environment variable before running.")
        raise SystemExit(1)

    prompt = "In one sentence, what is an Actor in Unreal Engine?"
    print(f"Sending: {prompt!r}\n")

    try:
        result = send_message(api_key, prompt)
    except urllib.error.HTTPError as exc:
        body = exc.read().decode()
        print(f"[ERROR] HTTP {exc.code}: {body}")
        raise SystemExit(1)

    content_blocks = result.get("content", [])
    text = next((b["text"] for b in content_blocks if b.get("type") == "text"), "")
    usage = result.get("usage", {})

    print(f"Response : {text}")
    print(f"Tokens   : {usage.get('input_tokens', '?')} in / {usage.get('output_tokens', '?')} out")
    print("\n[OK] Claude API connection is working correctly.")


if __name__ == "__main__":
    main()
