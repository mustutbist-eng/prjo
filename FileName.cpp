#include <iostream>
#include <string>
#include <windows.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>



using json = nlohmann::json;

using namespace std;







// SERVER RESPONSE BUFFER
string response_data;

// FUNCTION TO RECORD RESPONSE

size_t callmedady(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}








int main()
{



    string site;
    cout << "Hello Mr.Rhiger, enter the requeat for Wikipedia pls: ";
    getline(cin, site);


	// CURL INITIALIZATION IMPORTANT!!!!
    curl_global_init(CURL_GLOBAL_DEFAULT);


    //creates an object to perform a single HTTP request
    CURL* curl = curl_easy_init();


    //without this it doesn't work :(
    curl_easy_setopt(curl,
        CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl,
        CURLOPT_SSL_VERIFYHOST, 0L);

    //This is basically a sneaky CURL cammand pretending to be a browser;) but I have no clue how it actually works:(
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");






    //initialization check
    if (!curl) {
        cout << "initialization error" << endl;
 

        return 1;
    }

    // clear
    response_data.clear();



    // URL encoding
    char* encoded = curl_easy_escape(curl, site.c_str(), site.length());

	//error checking
    if (!encoded) {
        cout << "URL copu error." << endl;
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }


	// generating the final URL
    string url = "https://en.wikipedia.org/api/rest_v1/page/summary/" + string(encoded);
    curl_free(encoded);



    // request setup


	//setting URL
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	//data transfet to callmedady
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, callmedady);
    //saving the response 
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);
	//redirect resolution
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);


	// preforming an HTTP request
    CURLcode res = curl_easy_perform(curl);



	//receiving the HTTP response code
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);


    //network check
    if (res != CURLE_OK) {
        cout << "request error: " << curl_easy_strerror(res) << endl;
    }
    //HTTP check
    else if (http_code != 200) {
        cout << "Page not found (HTTP code  " << http_code << ")." << endl;
    }

	//successful request, parsing string into JSON object
    else {
        try {
            json j = json::parse(response_data);

            if (j.contains("extract")) {
                cout << "\nLink: https://en.wikipedia.org/wiki/" << site << endl;
                cout << "\nDescription:\n";
                cout << j["extract"].get<string>() << endl;
            }
            else {
                cout << "Description not found" << endl;
            }
        }
        catch (const json::exception& e) {
            cout << "JSON processing error: " << e.what() << endl;
        }
    }
	// memory cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();




	system("pause");
    return 0;
}