# Set DEEPSEEK_API_KEY to your API key before running this example.
# Set DEEPSEEK_FILE_PATH to a local JPEG, PNG, GIF, or WebP image.
import os
from openai import OpenAI

client = OpenAI(
    api_key=os.environ["DEEPSEEK_API_KEY"],
    base_url="https://api.deepseek.com",
    timeout=60.0,
)

with open(os.environ["DEEPSEEK_FILE_PATH"], "rb") as image:
    uploaded = client.files.create(file=image, purpose="user_data")
print(uploaded.model_dump_json(indent=2))
