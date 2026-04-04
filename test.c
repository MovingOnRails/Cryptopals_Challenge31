#include <stdio.h>
#include <string.h>
#include <curl/curl.h>

#include "../../set1/Challenge2/xorHelper.c"

// signature:
// 0x7af51ee0e84bc075c85833faf01619b7dc920dde


size_t silence_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    return size * nmemb;
}

long executeRequest(unsigned char* HMAC){
    // Build request
    unsigned char* url = malloc(96);
    if(!url){return 1;}
    memcpy(url, "http://localhost:9000/test?file=testfile.txt&signature=", 55);
    unsigned char* HMAC_Hex = malloc(41);
    if(!HMAC_Hex){return 1;}
    for(int i=0;i<20;i++){
        sprintf(HMAC_Hex + (i * 2), "%02x", HMAC[i]);
    }
    memcpy(url+55, HMAC_Hex, 41);

    // Send request to local server and return the status code
    CURL* curlHandle;
    CURLcode res;

    curlHandle = curl_easy_init();

    if(curlHandle){
        curl_easy_setopt(curlHandle, CURLOPT_URL, url);

        curl_easy_setopt(curlHandle, CURLOPT_WRITEFUNCTION, silence_callback);

        res = curl_easy_perform(curlHandle);

        long responseCode = 0;

        if(res == CURLE_OK){

            curl_easy_getinfo(curlHandle, CURLINFO_RESPONSE_CODE, &responseCode);

            curl_easy_cleanup(curlHandle);

            return responseCode;

        } else {
            curl_easy_cleanup(curlHandle);
            return 0;
        }
    }
}


void test1(){
    char hexString[41] = "7af51ee0e84bc075c85833faf01619b7dc920dde";
    int rawStringLength = 20;
    unsigned char* result = malloc(rawStringLength);
    result = hexStringToRawString(hexString, result);
    long requestStatus = executeRequest(result);

    char hexString2[41] = "7af51ee0e84bc075c85833faf01619b7dc920ddf";
    unsigned char* result2 = malloc(rawStringLength);
    result2 = hexStringToRawString(hexString2, result2);
    long requestStatus2 = executeRequest(result2);
    return;
}
int main(){

    // test1();

    return 0;
}