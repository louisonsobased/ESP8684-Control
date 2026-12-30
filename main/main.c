#include <string.h>
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_http_server.h"
#include "nvs_flash.h"

static const char page[] =
"<!DOCTYPE html><html lang='fr'><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>Louis Control</title><style>"
"*{box-sizing:border-box}body{margin:0;background:#10131c;color:white;font:18px Arial;text-align:center}"
"main{max-width:480px;margin:12vh auto;padding:24px}h1{color:#a6b3ff}"
"section{background:#1c2232;border-radius:20px;padding:24px;margin:20px 0}"
"button{background:#5265e8;color:white;border:0;border-radius:14px;padding:16px;width:100%;font-size:18px}"
"footer{color:#a4aec5;margin-top:35px;font-size:14px}</style>"
"<main><h1>ESP32 CONTROL</h1><p>NodeMCU ESP8684</p>"
"<section><h2>Wi-Fi</h2><p style='color:#65e5b3'>● Connecté</p></section>"
"<section><h2>État du système</h2><p id='etat'>En attente</p></section>"
"<button onclick=\"document.getElementById('etat').textContent='Interface fonctionnelle !'\">Tester la page</button>"
"<footer>Créé par louisosobased</footer></main></html>";

static esp_err_t root(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    return httpd_resp_send(req, page, HTTPD_RESP_USE_STRLEN);
}
void app_main(void) {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    wifi_config_t ap = {0};
    strcpy((char *)ap.ap.ssid, "LOUIS-ESP32");
    strcpy((char *)ap.ap.password, "louis1234");
    ap.ap.ssid_len = strlen("LOUIS-ESP32");
    ap.ap.channel = 1;
    ap.ap.max_connection = 4;
    ap.ap.authmode = WIFI_AUTH_WPA2_PSK;
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap));
    ESP_ERROR_CHECK(esp_wifi_start());
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;
    ESP_ERROR_CHECK(httpd_start(&server, &config));
    httpd_uri_t uri = {.uri="/", .method=HTTP_GET, .handler=root};
    ESP_ERROR_CHECK(httpd_register_uri_handler(server, &uri));
}
