# Set DEEPSEEK_API_KEY to your API key before running this example.
import json
import os
import sys
from openai import OpenAI

client = OpenAI(
    api_key=os.environ["DEEPSEEK_API_KEY"],
    base_url="https://api.deepseek.com/beta",
    timeout=60.0,
)

body = json.loads(sys.argv[1]) if len(sys.argv) > 1 else dict(
    model="deepseek-flash",
    prompt="def add(a, b):\n    ",
    suffix="\n",
    max_tokens=32,
    temperature=0,
    stream=False,
)
response = client.completions.create(**body)
print(response.model_dump_json(indent=2, exclude_unset=True))
