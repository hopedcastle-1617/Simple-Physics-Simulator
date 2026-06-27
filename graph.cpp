#include<bits/stdc++.h>

using namespace std;

#define PI 3.1416

// Sets the minimum distance between nodes, adding a gap for them not to collision
double distance(double A, double B){
    return (A + B + 2);
}

// Creates the random coordinates for the nodes to appear, here they're set randomly in a 20x20 square
void initializeNodes(double areas[], double radius[], double posX[], double posY[]){
    for(int i = 0; i < 9; i++){
        radius[i] = sqrt(areas[i] / PI);

        posX[i] = rand() % 20;
        posY[i] = rand() % 20;
    }
}

// Only prints the values for the X, Y positions and the corresponding radius in every iteration made
void printIteration(int iter, double posX[], double posY[], double radius[]){
    for(int i = 0; i < 9; i++){
        cout << iter << "," << i << "," << posX[i] << "," << posY[i] << "," << radius[i] << "\n";
    }
}

// Physics motor that numerically calculates the attraction/repulsion between nodes
void applyForces(int W[9][9], double posX[], double posY[], double radius[], double dt, int currentIt){
    double alpha = 1/log(currentIt + 2);            // Function used to calculate the cooling factor of the applied forces
    
    for(int i = 1; i < 9; i++){
        for(int j = 0; j < i; j++){
            
            int weight = W[i][j];
            
            double dx = (posX[i] - posX[j]);                                // Difference in the X position
            double dy = (posY[i] - posY[j]);                                // Difference in the Y position
            double actualD = sqrt(pow(dx, 2) + pow(dy, 2));     // Distance between the center of both nodes
            double d = distance(radius[i], radius[j]);
            
            if(actualD == 0) actualD = 0.001;                               // For avoiding dividing by 0, if the distance between centroid overlap it sets them to a nearly 0 distance

            double fTopo = 0.0;

            if(weight > 0){
                double k = (W[i][j]/10.0);
                // If the correlation between nodes is positive, calculates the attraction force with Hooke's law
                fTopo = k * (actualD - d);
            }
            else if(weight < 0){
                double c = pow(d, 3);
                // If the correlation between nodes is negative, calculates the attraction force with Coulomb's law
                fTopo = -(c/pow(actualD,2));
                if(fTopo < -5.0) fTopo = -5.0;                              // Creates a boundry condition to avoid unwanted behavior
            }

            fTopo *= alpha;                                                 // Adds the cooling factor to avoid infinite energy conditions

            double crash = 0.0;

            if(actualD < d){
                double kCrash = 8.0;
                // If the nodes overlap the system gives them an additional force for them to sepparate
                crash = -kCrash * (d - actualD);
            }

            double fTotal = (fTopo + crash) * dt;                           // Returns the total force applied to each node

            // To avoid unwanted behavior this boundaries are set
            if(fTotal > 1.0) fTotal = 1.0;
            if(fTotal < -1.0) fTotal = -1.0;

            double cos = fTotal * (dx/actualD);                             // Calculates the force applied in the X axis
            double sen = fTotal * (dy/actualD);                             // Calculates the force applied in the Y axis

            posX[i] -= cos;
            posY[i] -= sen;
            // Sums/Substract the axis force to the position of the nodes
            posX[j] += cos;
            posY[j] += sen;
        }
    }

    double centerX = 10.0, centerY = 10.0;
    double dMax = 50.0;                                                     // Sets the maximum distance between the centers of each node

    for(int i = 0; i < 9; i++){
        double centerD = sqrt(pow(posX[i] - centerX, 2) + pow(posY[i] - centerY, 2));
        
        if(centerD > dMax){
            double returnForce = (centerD - dMax) * 0.89;                   // If the distance between nodes is more that the maximum distance, it applies a "return force" set with the viscocity constant of air at 25.0 °C
            posX[i] -= returnForce * ((posX[i] - centerX)/centerD);
            posY[i] -= returnForce * ((posY[i] - centerY)/centerD);
        }
    }
}

int main(){
    srand(time(0));
    
    // Adjacency matrix with the correlation between nodes
    int W[9][9] =  {{0, 10, 8, 0, -5, 0, 2, 0, 0},
                    {10, 0, 9, 1, 0, 0, 0, 0, 0},
                    {8, 9, 0, -8, 0, 0, 0, 0, 4},
                    {0, 1, -8, 0,  10, 7, 0, 3, 0},
                    {-5, 0, 0, 10, 0, 8, 0, 0, 0},
                    {0, 0, 0, 7, 8, 0, -6, 0, 0},
                    {2, 0, 0, 0, 0, -6, 0, 9, 9},
                    {0, 0, 0, 3, 0, 0, 9, 0, 7},
                    {0, 0, 4, 0, 0, 0, 9, 7, 0}};

    double areas[9] = { 12, 9, 25, 4, 32,
                         32, 48, 10, 6};                    // Total area of the nodes
    
    double radius[9];
    double posX[9];
    double posY[9];

    initializeNodes(areas, radius, posX, posY);

    double dt = 0.1;

    cout << "iteracion,nodo,x,y,radius\n";

    for(int iter = 0; iter < 1200; iter++){                                 // It creates 1,200 coordinates for each node, updating them with the applyForces function
        
        printIteration(iter, posX, posY, radius);
        
        applyForces(W, posX, posY, radius, dt, iter);
    }

    return 0;
}