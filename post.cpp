#include <curl/curl.h>
#include <iostream>
#include <string>

using namespace std;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    // we are writing content chunks data and appending it to user_p and returning its size to WRITE FUNCTION
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

fetchPOST(string& url, string& jsonData){
    CURL *curl=curl_easy_init();
    if(curl){
        string response;
        struct curl_slist* headers=NULL;
        // append headers in slist
        headers=curl_slist_append(headers, "Content-Type: application/json");
        // pass the url as string to curl
        curl_easy_setopt(curl, CURL_OPT_URL, url.c_str());
        // enable a LONG INTEGER value post
        curl_easy_setopt(curl, CURL_OPT_POST, 1L);
        // use content type as application/json for header
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        // post json data
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str);
        // manage recieved data chunks of varying size
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        // write response data
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        // perform api call
        CURLcode res = curl_easy_perform(curl);
        if(res != CURLE_OK){
            cerr << "cURL Error: " << curl_easy_strerror(res) << std::endl;
        }
        else{
            cout << "Response: " << response << std::endl;
        }
        // free up whole slist from headers
        curl_slist_free_all(headers);
        // cleanup the curl
        curl_easy_cleanup(curl);
    }
}

int main() {
    string todo=R"({"title": "Building a CPP Project", "completed": false})";
    fetchPOST("http://localhost:3000/todos", todo);
}