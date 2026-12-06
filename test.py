import requests
import json

INSTANCE = "dev503150.service-now.com"
CLIENT_ID = "21404cf5277c45db81a72452c1e67c93"
CLIENT_SECRET = "p-Q13g.uE8J#<z$?T+]4`T~+5y6gtnfC"
USERNAME = "abel.tuter"
PASSWORD = "!Wz*RCuX}LH%Nu,3[->}h3DF%q7?>Hr)9,YvZJUqO5BAGHP6R=#.6%i{IjOaPLeJiDp4P:Yl3Ran38Npfe29$zAVnLu0rL?SSvnv"

# 1. Obtain the OAuth 2.0 Access Token
token_urlB = f"https://{INSTANCE}/oauth_token.do"
token_payload = {
    "grant_type": "password",
    "client_id": CLIENT_ID,
    "client_secret": CLIENT_SECRET,
    "username": USERNAME,
    "password": PASSWORD,
}

token_response = requests.post(token_urlB, data=token_payload)

token_response.raise_for_status()
token_response_json = json.loads(token_response.text[:500])
access_token = token_response_json["access_token"]
print("Access Token:", access_token)

# 2. Query the ServiceNow Table API
table_name = "sc_cat_item"
table_url = f"https://{INSTANCE}/api/now/table/{table_name}"

headers = {
    "Authorization": f"Bearer {access_token}",
    "Accept": "application/json",
    "Content-Type": "application/json",
}

# Optional query parameters to filter results and limit payload size
params = {
    "sysparm_display_value": "true",
    "sysparm_fields": "name",
    "sysparm_limit": 10,
}

data_response = requests.get(table_url, headers=headers, params=params)

data_response.raise_for_status()

# Parse and print the records
records = json.loads(data_response.text[:500])
for record in records.get('result'):
    print('record: ',record)

