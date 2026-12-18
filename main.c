#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <math.h>

// ce code s'inspire énormément de 
// "Terminal is All You Need" par "Tsoding"
// cf : "https://www.youtube.com/watch?v=hKXsGZGeOic"

// le but est de dessiner un triangle arc en ciel qui tourne

// On pose :
// di=∥Pi−P∥

// Et :
// θi=∠(Pi−P,Pi+1−P)

// Les poids sont définis par :
// wi=tan⁡((θi−1/2)+tan⁡(θi/2)) / di

// Les indices sont cycliques : après n−1, on revient à 0.

// On normalise ensuite les poids :
// λi=wi/∑jwj

// Et on obtient :
// C(P)=∑iλiCi

// Cette méthode fonctionne pour des polygones convexes et permet de respecter exactement les couleurs des sommets.


struct RGB {
    int r;
    int g;
    int b;
};

typedef struct RGB RGB;

struct Point{
    float x;
    float y;
};

typedef struct Point Point;

int main(){

    int n = 3;

    int scale = 2;
    int width = 20*scale;
    int height = 10*scale;


    RGB coolor_points[n];
    for (int indice = 0; indice < n; ++indice ){
        RGB coolor_point;
        coolor_point.r = 255;
        coolor_point.g = 0;
        coolor_point.b = 0;  
        coolor_points[indice] = coolor_point;
    }
    coolor_points[1].g = 255; // TEMP - test

    // // couleur des 3 points de notre triangle 
    // int r1 = 255, g1 = 0  , b1 = 0  ;
    // int r2 = 0  , g2 = 255, b2 = 0  ;
    // int r3 = 0  , g3 = 0  , b3 = 255;

    // rotation d'un triangle de "step" rad => symetrie
    float step = (float) 2*M_PI/n;
    // petite variation pour tourner progressivement le triangle
    float angle = 0.0;

    for (;;) {
        printf("\e[2J"); // clear screen
        printf("\e[?2026h"); // stop redrawing screen // dont work ?


        // coordonée des n points
        Point points[n];
        for (int indice =0; indice < n; ++indice){
            Point pi;
            pi.x = cosf(angle + step*indice)*width *0.5 + width *0.5;
            pi.y = sinf(angle + step*indice)*height*0.5 + height*0.5;
            points[indice] = pi;
        }

        // // coordonnée des 3 points
        // // remarquez que (x2,y2) et (x3,y3) s'obtiennent par une rotation de 2PI/3 et 4PI/3 rad
        // float x1 = cosf(angle + step*0)*width *0.5 + width *0.5, x2 = cosf(angle + step*1)*width *0.5 + width *0.5, x3 = cosf(angle + step*2)*width *0.5 + width *0.5;
        // float y1 = sinf(angle + step*0)*height*0.5 + height*0.5, y2 = sinf(angle + step*1)*height*0.5 + height*0.5, y3 = sinf(angle + step*2)*height*0.5 + height*0.5;

        // d'un point de vue algébrique :
        //
        // soit p = (x,y) un point de l'espace width X height
        // soit u1, u2, u3 trois segments reliant p à p1, p2, p3 respectivement.
        // la quantité de rouge/bleu/vert de p est proportionnel à la distance entre p 
        // et le point full rouge/vert/bleu (p1, p2, ou p3)
        // on peut donc voir u1, u2, u3 comme des ratios
        // on a donc u1 + u2 + u3 = 1 (100%)
        // de plus, soit r,g,b le code couleur de p.
        // et soit r1/2/3 g1/2/3 b1/2/3, le code couleur respectif de p1/2/3
        // par ce qui précède on a  
        //  r = u1 * r1 + u2 * r2 + u3 * r3
        // ie : la quantité de rouge de p est un mélange de la quantité de rouge 
        // des 3 points de ref, pondéré par la distance de ces 3 points
        // même chose pour g et b
        // donc, la position de p par rapport à p1,p2,p3 détermine la couleur de p
        // on considère donc le système suivante
        // { u1 + u2 + u3 = 1  
        // { u1*x1 + u2*x2 + u3*x3 = x
        // { u1*y1 + u2*y2 + u3*y3 = y
        // équivalent à 
        // { u3 = 1 - u2 - u1
        // { u1*(x1-x3) + u2*(x2-x3) = x - x3
        // { u1*(y1-y3) + u2*(y2-y3) = y - y3
        // qu'on peut représenter matriciellement par 
        // AU = B
        // avec 
        // A = ((x1-x3) (x2-x3)
        //     ((y1-y3) (y2-y3))
        // U = (u1)
        //     (u2)
        // B = (x-x3)
        //     (y-y3)
        // ce système à une unique solution ssi A est inversible
        // ie si det(A)
        float det = (points[0].x-points[2].x)*(points[1].y-points[2].y) - (points[0].y-points[2].y)*(points[1].x-points[2].x); 
        // est non nul
        assert(det != 0); // normallement ce sera toujours le cas
        // dans ce cas 
        // A^{-1} = ((y2-y3) (x2-x3))
        //          ((x1-x3) (y1-y3))
        // et U = A^{-1}B ...

        // faut expliciter le système matriciel
        // faut calculer le déterminant d'une matrice n*n
        
        for (int y = 0; y < height ; ++y) {
            for (int x = 0; x < width; ++x){
                

                float weight[n];

                // ... U =
                weight[0] = (points[1].y-points[2].y)*(x-points[2].x)/det - (points[1].x-points[2].x)*(y-points[2].y)/det;
                weight[1]= (points[0].x-points[2].x)*(y-points[2].y)/det - (points[0].y-points[2].y)*(x-points[2].x)/det;
                // recall u3 + u2 + u1 = 1
                weight[2] = 1 - weight[0] - weight[1];

                // notre point p est dans le triangle ssi les distances u1/2/3 sont positives et < à 1
                if (!(weight[0]>=0 && weight[1]>=0 && weight[2]>=0 && weight[0] <= 1.0 && weight[1] <= 1.0 && weight[2] <= 1.0)){
                    printf(" ");
                    continue;
                }

                int r = 0, g = 0, b = 0;

                for (int i = 0; i < n ;++i) {
                    r += coolor_points[i].r * weight[i];
                    g += coolor_points[i].g * weight[i];
                    b += coolor_points[i].b * weight[i];
                }
                
                // int r = (u1)*r1 + (u2)*r2 + (u3)*r3;
                // int g = (u1)*g1 + (u2)*g2 + (u3)*g3; 
                // int b = (u1)*b1 + (u2)*b2 + (u3)*b3;
                // evil dark magic de chararctère d'échappement
                printf("\033[38;2;%d;%d;%dm█",r,g,b);
            }
            printf("\033[0m\n");
        }
        printf("\e[?2026h"); // again pour débloquer stdout 
        usleep(16 * 1000);
        angle += 0.03;
    }
    return 0;
}