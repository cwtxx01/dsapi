# Set DEEPSEEK_API_KEY to your API key before running this example.
# Set DEEPSEEK_FILE_ID to the id returned by the upload example.
import os
from openai import OpenAI

client = OpenAI(
    api_key=os.environ["DEEPSEEK_API_KEY"],
    base_url="https://api.deepseek.com",
    timeout=60.0,
)

deleted = client.files.delete(os.environ["DEEPSEEK_FILE_ID"])
print(deleted.model_dump_json(indent=2))
