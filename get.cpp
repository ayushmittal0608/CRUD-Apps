#include <curl/curl.h>
#include <iostream>
#include <string>

using namespace std;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void fetchGET(string& url){
    CURL* curl=curl_easy_init();
    if(curl){
        string response;
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        CURLcode res = curl_easy_perform(curl);
        if(res != CURLE_OK)
            cerr << "cURL Error: " << curl_easy_strerror(res) << endl;
        else
            cout << "Response: " << response << endl;

        curl_easy_cleanup(curl);
    }
}

int main(){
    fetchGET("http:localhost:3000/todos");
    return 0;
}