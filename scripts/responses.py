# Set DEEPSEEK_API_KEY to your API key before running this example.
import os
from openai import OpenAI

client = OpenAI(
    api_key=os.environ["DEEPSEEK_API_KEY"],
    base_url="https://api.deepseek.com",
    timeout=60.0,
)

response = client.responses.create(
    model="deepseek-flash",
    input="Say hello.",
    max_output_tokens=32,
    reasoning={"effort": "none"},
    stream=False,
)
print(response.model_dump_json(indent=2))
