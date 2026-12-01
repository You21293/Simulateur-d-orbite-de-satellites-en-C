#include <math.h>
#include <stdio.h>

#define G 6.67430e-11
#define MASSE_TERRE 5.972e24
#define RAYON_TERRE 6371000.0
#define NB_SATELLITES 4
#define PI 3.14159265358979323846
#define SEUIL_ALERTE 50000.0

typedef struct {
    char nom[50];
    double altitude; /* m */
    double masse;    /* kg */
    double angle;    /* degrés */

    double vitesse; /* m/s */
    double periode; /* s */
} Satellite;

/* Calculs physiques pour une orbite circulaire autour de la Terre. */
double calculVitesse(double altitude) {
    double rayon_orbital = RAYON_TERRE + altitude;
    return sqrt((G * MASSE_TERRE) / rayon_orbital);
}

double calculPeriode(double altitude) {
    double rayon_orbital = RAYON_TERRE + altitude;
    return (2.0 * PI * rayon_orbital) / calculVitesse(altitude);
}

/* Initialise les propriétés calculées d'un satellite. */
void initialiserSatellite(Satellite *sat, const char *nom, double altitude,
                          double masse, double angle) {
    int i = 0;

    while (nom[i] != '\0' && i < (int)sizeof(sat->nom) - 1) {
        sat->nom[i] = nom[i];
        i++;
    }
    sat->nom[i] = '\0';

    sat->altitude = altitude;
    sat->masse = masse;
    sat->angle = fmod(angle, 360.0);
    if (sat->angle < 0.0) {
        sat->angle += 360.0;
    }

    sat->vitesse = calculVitesse(altitude);
    sat->periode = calculPeriode(altitude);
}

/* Lit les données d'un satellite; les noms saisis sont sans espaces. */
int saisirSatellite(Satellite *sat) {
    char nom[50];
    double altitude_km;
    double masse;
    double angle;

    printf("\nNom du satellite (sans espaces) : ");
    if (scanf("%49s", nom) != 1) {
        return 0;
    }

    printf("Altitude (km, positive ou nulle) : ");
    if (scanf("%lf", &altitude_km) != 1 || !isfinite(altitude_km) ||
        altitude_km < 0.0) {
        return 0;
    }

    printf("Masse (kg, positive) : ");
    if (scanf("%lf", &masse) != 1 || !isfinite(masse) || masse <= 0.0) {
        return 0;
    }

    printf("Angle initial (degrés) : ");
    if (scanf("%lf", &angle) != 1 || !isfinite(angle)) {
        return 0;
    }

    initialiserSatellite(sat, nom, altitude_km * 1000.0, masse, angle);
    return 1;
}

void afficherSatellite(Satellite sat) {
    printf("\n=============================\n");
    printf("Satellite : %s\n", sat.nom);
    printf("Altitude : %.0f km\n", sat.altitude / 1000.0);
    printf("Masse : %.2f kg\n", sat.masse);
    printf("Angle initial : %.2f degrés\n", sat.angle);
    printf("Vitesse circulaire : %.2f m/s\n", sat.vitesse);
    printf("Période : %.2f min\n", sat.periode / 60.0);
}

/* Affiche l'angle théorique d'une orbite circulaire pendant une heure. */
void simulerOrbite(Satellite sat) {
    int temps;

    printf("\n--- Simulation %s ---\n", sat.nom);
    for (temps = 0; temps <= 3600; temps += 600) {
        double angle = fmod(sat.angle + (360.0 * temps) / sat.periode, 360.0);
        printf("Temps : %4d s | Angle : %.2f degrés\n", temps, angle);
    }
}

/* Distance euclidienne entre deux positions dans un même plan orbital. */
double distanceSatellites(Satellite s1, Satellite s2) {
    double rayon1 = RAYON_TERRE + s1.altitude;
    double rayon2 = RAYON_TERRE + s2.altitude;
    double angle1 = s1.angle * PI / 180.0;
    double angle2 = s2.angle * PI / 180.0;
    double dx = rayon2 * cos(angle2) - rayon1 * cos(angle1);
    double dy = rayon2 * sin(angle2) - rayon1 * sin(angle1);

    return hypot(dx, dy);
}

int main(void) {
    Satellite flotte[NB_SATELLITES];
    int i;
    int j;

    printf("===================================\n");
    printf(" SIMULATEUR D'ORBITE DE SATELLITES\n");
    printf("===================================\n");

    for (i = 0; i < NB_SATELLITES; i++) {
        printf("\n===== SATELLITE %d =====\n", i + 1);
        if (!saisirSatellite(&flotte[i])) {
            fprintf(stderr, "\nSaisie invalide. Vérifiez les valeurs et relancez.\n");
            return 1;
        }
    }

    printf("\n\n===== DONNÉES =====\n");
    for (i = 0; i < NB_SATELLITES; i++) {
        afficherSatellite(flotte[i]);
    }

    printf("\n\n===== SIMULATION =====\n");
    for (i = 0; i < NB_SATELLITES; i++) {
        simulerOrbite(flotte[i]);
    }

    printf("\n\n===== DISTANCES INITIALES =====\n");
    for (i = 0; i < NB_SATELLITES; i++) {
        for (j = i + 1; j < NB_SATELLITES; j++) {
            double distance = distanceSatellites(flotte[i], flotte[j]);
            printf("%s - %s : %.2f km\n", flotte[i].nom, flotte[j].nom,
                   distance / 1000.0);
            if (distance < SEUIL_ALERTE) {
                printf("ALERTE : distance initiale inférieure à 50 km.\n");
            }
        }
    }

    return 0;
}
