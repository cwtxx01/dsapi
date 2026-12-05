# Set DEEPSEEK_API_KEY to your API key before running this example.
import json
import os
import sys
from openai import OpenAI

client = OpenAI(
    api_key=os.environ["DEEPSEEK_API_KEY"],
    base_url="https://api.deepseek.com",
    timeout=60.0,
)

body = json.loads(sys.argv[1]) if len(sys.argv) > 1 else dict(
    model="deepseek-flash",
    input="Say hello.",
    max_output_tokens=32,
    reasoning={"effort": "none"},
    stream=False,
)
response = client.responses.create(**body)
print(response.model_dump_json(indent=2, exclude_unset=True))
