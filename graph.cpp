#include<bits/stdc++.h>

using namespace std;

#define PI 3.1416

double distance(double A, double B){
    return (A + B + 2);
}

void initializeNodes(double areas[], double radius[], double posX[], double posY[]){
    for(int i = 0; i < 9; i++){
        radius[i] = sqrt(areas[i] / PI);

        posX[i] = rand() % 20;
        posY[i] = rand() % 20;
    }
}

void printIteration(int iter, double posX[], double posY[], double radius[]){
    for(int i = 0; i < 9; i++){
        cout << iter << "," << i << "," << posX[i] << "," << posY[i] << "," << radius[i] << "\n";
    }
}

void applyForces(int W[9][9], double posX[], double posY[], double radius[], double dt, int currentIt){
    double alpha = 1/log(currentIt + 2);

    if(alpha < 0.0) alpha = 0.0;
    
    for(int i = 1; i < 9; i++){
        for(int j = 0; j < i; j++){
            
            int weight = W[i][j];
            
            double dx = (posX[i] - posX[j]);
            double dy = (posY[i] - posY[j]);
            double actualD = sqrt(pow(dx, 2) + pow(dy, 2));
            double d = distance(radius[i], radius[j]);
            
            if(actualD == 0) actualD = 0.001;

            double fTopo = 0.0;

            if(weight > 0){
                double k = (W[i][j]/10.0);

                fTopo = k * (actualD - d);
            }
            else if(weight < 0){
                double c = pow(d, 3);
                
                fTopo = -(c/pow(actualD,2));
                if(fTopo < -5.0) fTopo = -5.0;
            }

            fTopo *= alpha;

            double crash = 0.0;

            if(actualD < d){
                double kCrash = 8.0;

                crash = -kCrash * (d - actualD);
            }

            double fTotal = (fTopo + crash) * dt;

            if(fTotal > 1.0) fTotal = 1.0;
            if(fTotal < -1.0) fTotal = -1.0;

            double cos = fTotal * (dx/actualD);
            double sen = fTotal * (dy/actualD);

            posX[i] -= cos;
            posY[i] -= sen;

            posX[j] += cos;
            posY[j] += sen;
        }
    }

    double centerX = 8.0, centerY = 8.0;
    double dMax = 50.0;

    for(int i = 0; i < 9; i++){
        double centerD = sqrt(pow(posX[i] - centerX, 2) + pow(posY[i] - centerY, 2));
        
        if(centerD > dMax){
            double returnForce = (centerD - dMax) * 0.89;
            posX[i] -= returnForce * ((posX[i] - centerX)/centerD);
            posY[i] -= returnForce * ((posY[i] - centerY)/centerD);
        }
    }
}

int main(){
    srand(time(0));
    
    int W[9][9] =  {{0, 10, 8, 0, -5, 0, 2, 0, 0},
                    {10, 0, 9, 1, 0, 0, 0, 0, 0},
                    {8, 9, 0, -8, 0, 0, 0, 0, 4},
                    {0, 1, -8, 0,  10, 7, 0, 3, 0},
                    {-5, 0, 0, 10, 0, 8, 0, 0, 0},
                    {0, 0, 0, 7, 8, 0, -6, 0, 0},
                    {2, 0, 0, 0, 0, -6, 0, 9, 9},
                    {0, 0, 0, 3, 0, 0, 9, 0, 7},
                    {0, 0, 4, 0, 0, 0, 9, 7, 0}};

    double areas[9] = {12, 9, 25, 4, 32, 32, 48, 10, 6};
    
    double radius[9];
    double posX[9];
    double posY[9];

    initializeNodes(areas, radius, posX, posY);

    double dt = 0.1;

    cout << "iteracion,nodo,x,y,radio\n";

    for(int iter = 0; iter < 1200; iter++){
        
        printIteration(iter, posX, posY, radius);
        
        applyForces(W, posX, posY, radius, dt, iter);
    }

    return 0;
}