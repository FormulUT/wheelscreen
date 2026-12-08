#include <SoftwareSerial.h>

// RX Nano = D10 (fil bleu Nextion TX), TX Nano = D11 (fil jaune Nextion RX)
SoftwareSerial nextion(10, 11);

const int RPM_MAX = 14400;
const unsigned long INTERVALLE_MS = 100; // 20 mises à jour/seconde max

unsigned long dernierEnvoi = 0;
int ancienRpm = -1;
int ancienNiveauRPM = -1;
int ancienT_huile;
int ancienT_moteur;
int ancienVitesse;



void envoyerNextion(const char* composant, int valeur) {
  nextion.print(composant);
  nextion.print("=");
  nextion.print(valeur);
  nextion.write(0xFF);
  nextion.write(0xFF);
  nextion.write(0xFF);
}

void setup() {
  Serial.begin(9600);   // Moniteur série PC pour le débogage
  nextion.begin(9600);  // Communication avec le NX4832K035
  delay(500);           // Laisse le temps au Nextion de démarrer
}

int niveauJaugeRPM;
int rpm=0;

int T_huile;
int T_moteur;
int vitesse;
int rapport;

void loop() {

  // --- TEST TEMPORAIRE : fait monter les RPM en boucle de 0 à 8000 ---
  // Remplacez ces 2 lignes par la lecture réelle de votre capteur RPM
  if (millis() - dernierEnvoi >= INTERVALLE_MS) {
    dernierEnvoi = millis();
    rpm = (rpm + 200) % (RPM_MAX + 200);
    vitesse = (vitesse + 10) % (310);
    T_huile=vitesse;
    T_moteur=vitesse;
    rapport=2;
    

    niveauJaugeRPM = map(rpm, 0, RPM_MAX, 0, 100);
    niveauJaugeRPM = constrain(niveauJaugeRPM, 0, 100);

    if (rpm != ancienRpm) {
      envoyerNextion("rpm.val", rpm);
      Serial.print("rpm : ");
      Serial.println(rpm);
      ancienRpm = rpm;
      
    }
    if (niveauJaugeRPM != ancienNiveauRPM) {
      envoyerNextion("jauge_rpm.val", niveauJaugeRPM);
      Serial.print("Niveau Jauge : ");
      Serial.println(niveauJaugeRPM);
      ancienNiveauRPM = niveauJaugeRPM;
    }
    //Temp_Huile
    if (T_huile != ancienT_huile) {
      envoyerNextion("T_huile.val", T_huile);
      Serial.print("Temp huile : ");
      Serial.println(T_huile);
      ancienT_huile = T_huile;
    }
    //Temp_moteur
    if (T_moteur != ancienT_moteur) {
      envoyerNextion("T_moteur.val", T_moteur);
      Serial.print("Temp moteur : ");
      Serial.println(T_moteur);
      ancienT_moteur = T_moteur;
    }

    //Vitesse
    if (vitesse != ancienVitesse) {
      envoyerNextion("vitesse.val", vitesse);
      Serial.print("Vitesse : ");
      Serial.println(vitesse);
      ancienVitesse = vitesse;
    }
    envoyerNextion("rapport.val", rapport);


  }
}