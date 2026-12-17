#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "linked_list.h"
#include <string>

struct MinMax {
    double volMin=0, volMax=0;
    double kualMin=0, kualMax=0;
    double kontMin=0, kontMax=0;
    double kebMin=0, kebMax=0;
    double defMin=0, defMax=0;
    double jarMin=0, jarMax=0;
    bool initialized = false;
};

double normalizeScore(double x, double minVal, double maxVal, bool higherIsBetter);
// M1 - Pemantauan (total bobot 100%)
double scoreVolumeTersedia(double volume, double minVal, double maxVal);
double scoreIndeksKualitas(double indeks, double minVal, double maxVal);
double scoreKontinuitas(double jam, double minVal, double maxVal);
double calculateM1Score(double scoreVolume, double scoreKualitas, double scoreKontinuitas);
// M2 - Distribusi (total bobot 100%)
double hitungDefisit(double kebutuhan, double volumeTersedia);
double scoreKebutuhanAir(double kebutuhan, double minVal, double maxVal);
double scoreDefisitKebutuhan(double defisit, double minVal, double maxVal);
double scoreJarakDistribusi(double jarak, double minVal, double maxVal);
double calculateM2Score(double scoreKebutuhan, double scoreDefisit, double scoreJarak);
void collectMinMax(Node* head, MinMax& mm);
void calculateScores(Node* head);
int collectValidToArray(Node* head, Candidate out[], int maxN);
bool isBetterRanking(const Candidate& a, const Candidate& b);
void selectionSortRanking(Candidate arr[], int n);
Node* linearSearchById(Node* head, const std::string& id);
Node* linearSearchByNama(Node* head, const std::string& nama);
void buildRanking(Node* head, Candidate ranked[], int& nValid);
void showRanking(Node* head);

#endif
