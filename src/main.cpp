// Source : http://www.iotsharing.com/2017/05/tcp-udp-ip-with-esp32.html
// Source : https://www.dfrobot.com/blog-948.html

#include <Arduino.h>
#include "secrets.h"
#include "WiFi.h"

// Nom du réseau et mot de passe définis dans secrets.h
const char *ssid = WIFI_SSID;
const char *password = WIFI_PASSWORD;

// Adresse IP et port du serveur TCP cible
const char *host = "10.20.60.117";
const int port = 10000;

// Convertit le type d'encryption retourné par l'API WiFi en chaîne lisible
String translateEncryptionType(wifi_auth_mode_t encryptionType)
{
  switch (encryptionType)
  {
  case (WIFI_AUTH_OPEN):
    return "Open";
  case (WIFI_AUTH_WEP):
    return "WEP";
  case (WIFI_AUTH_WPA_PSK):
    return "WPA_PSK";
  case (WIFI_AUTH_WPA2_PSK):
    return "WPA2_PSK";
  case (WIFI_AUTH_WPA_WPA2_PSK):
    return "WPA_WPA2_PSK";
  case (WIFI_AUTH_WPA2_ENTERPRISE):
    return "WPA2_ENTERPRISE";
  default:
    return "UNKNOWN";
  }
  // Défaut de sécurité — ne devrait pas être atteint
  return "UNKNOWN";
}

// Parcourt les réseaux WiFi détectés et affiche des informations dans le moniteur série
void scanNetworks()
{
  int numberOfNetworks = WiFi.scanNetworks();

  // Petite pause pour laisser le terminal afficher proprement les informations
  delay(3000);

  Serial.print("Number of networks found: ");
  Serial.println(numberOfNetworks);

  for (int i = 0; i < numberOfNetworks; i++)
  {
    // Nom du réseau (SSID)
    Serial.print("Network name: ");
    Serial.println(WiFi.SSID(i));

    // Intensité du signal en dBm
    Serial.print("Signal strength: ");
    Serial.println(WiFi.RSSI(i));

    // Adresse MAC du point d'accès
    Serial.print("MAC address: ");
    Serial.println(WiFi.BSSIDstr(i));

    // Type de chiffrement (WPA/WPA2/etc.)
    Serial.print("Encryption type: ");
    String encryptionTypeDescription = translateEncryptionType(WiFi.encryptionType(i));
    Serial.println(encryptionTypeDescription);

    Serial.println("-----------------------");
  }
}

// Se connecte au réseau WiFi en boucle jusqu'à réussite
void connectToNetwork()
{
  WiFi.begin(ssid, password);

  // Attendre la connexion (bloquant) — améliorer si besoin (timeout, gestion d'erreurs)
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Establishing connection to WiFi..");
  }

  Serial.println("Connected to network");
}

// Établit une connexion TCP vers le serveur défini et envoie un message texte
void sendMessageToTCPServer() {
  Serial.println("Send TCP message to server");
  WiFiClient client;

  // Tenter la connexion au serveur (retourne false si échec)
  if (!client.connect(host, port))
  {
    Serial.println("connection failed");
    return;
  }

  // Envoyer une chaîne simple au serveur
  client.print("My name is ESP32-Teacher");

  // Fermer proprement la connexion
  client.stop();
}

void setup()
{
  // Initialisation du port série pour debug
  Serial.begin(115200);

  // Affiche l'adresse MAC de la MCU
  Serial.println("MCU MAC address: " + WiFi.macAddress());

  // Scanner les réseaux disponibles et se connecter au réseau configuré
  scanNetworks();
  connectToNetwork();

  // Affiche l'adresse MAC et l'adresse IP locale une fois connecté
  Serial.println(WiFi.macAddress());
  Serial.println(WiFi.localIP());
}

void loop()
{
  // Envoie périodiquement un message au serveur TCP toutes les 2 secondes
  sendMessageToTCPServer();
  delay(2000);
}