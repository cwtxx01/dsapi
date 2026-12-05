# Set DEEPSEEK_API_KEY to your API key before running this example.
import os
import requests

response = requests.post(
    "https://api.deepseek.com/v1/tools/fetch",
    headers={"Authorization": f"Bearer {os.environ['DEEPSEEK_API_KEY']}"},
    json={"url": "https://api-docs.deepseek.com/zh-cn/"},
    timeout=60,
)
response.raise_for_status()
page = response.json()
print(page["title"])
print(page["content"])
