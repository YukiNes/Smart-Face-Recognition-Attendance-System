#include <fstream>
#include <string>
#include <iterator>
#include <iostream>
#include <curl/curl.h>
#include <sstream>
#include <jsoncpp/json/json.h>
#include "config.h"

using namespace std;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
	((std::stringstream *)userp) -> write((char *)contents, size*nmemb);
	return size*nmemb;
}

int main(int argc, char* argv[])
{	
	if (argc < 3)
		return 1;
		
	std::string filePath(argv[1]);
	std::string question(argv[2]);
	
	std::ifstream recordFile(filePath.c_str());
	if(!recordFile)
	{
		cout << "File open failed!" << endl;
		return 1;
	}
	
	std::string content((std::istreambuf_iterator<char>(recordFile)), std::istreambuf_iterator<char>());
	
	recordFile.close();
	
	CURL * curl = curl_easy_init();
	if(!curl)
	{
		cout << "Curl init Failed!" << endl;
		return 1;
	}
	
	const std::string url = "https://api.deepseek.com/chat/completions";
	const std::string type = "Content-Type: application/json";
	const std::string Authorization = "Authorization: Bearer " + DeepSeekConfig::API_KEY;
	
	struct curl_slist * headers = nullptr;
	headers = curl_slist_append(headers, type.c_str());
	headers = curl_slist_append(headers, Authorization.c_str());
	
	Json::Value request_body;
	request_body["model"] = "deepseek-chat";
	request_body["stream"] = false;
	
	Json::Value system_msg;
	system_msg["role"] = "system";
	system_msg["content"] = "You are a helpful assistant";
	
	Json::Value user_msg;
	std::string prompt = content + " " + question;
	user_msg["role"] = "user";
	user_msg["content"] = prompt.c_str();
	
	Json::Value messages(Json::arrayValue);
	messages.append(system_msg);
	messages.append(user_msg);
	
	request_body["messages"] = messages;
	
	Json::FastWriter writer;
	std::string post_data = writer.write(request_body);
	
	std::stringstream response_stream;
	
	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_data.c_str());
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_stream);
	
	CURLcode res = curl_easy_perform(curl);
	if(res != CURLE_OK)
	{
		cout << "Curl perform failed!" << endl;
		curl_easy_cleanup(curl);
		return 1;
	}
	
	Json::Value response_json;
	Json::CharReaderBuilder reader;
	std::string errs;
	
	if (!Json::parseFromStream(reader, response_stream, &response_json, &errs))
	{
		std::cerr << "Failed to parse Json: " << errs << endl;
		curl_easy_cleanup(curl);
		return 1;
	}
	
	if (response_json.isMember("error"))
	{	
		std::cerr << "API Error: " << response_json["error"]["message"].asString() << endl;
		curl_easy_cleanup(curl);
		return 1;
	}
	
	if (response_json.isMember("choices") && !response_json["choices"].empty() )
	{
		Json::Value response_message = response_json["choices"][0]["message"];
		cout << "Role: " << response_message["role"].asString() << endl;
		cout << "Content: " << response_message["content"].asString() << endl;
		
		std::ofstream reportFile("report.txt");
		if(reportFile.is_open())
		{
			reportFile << response_message["content"].asString();
			reportFile.close();
		}
		else
		{
			std::cerr << "Report file open failed!" << endl;
		}
	}
	else
	{
		std::cerr << "Unexpected response format!" << endl;
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
	}
		
	return 0;
}
