#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <math.h>

// ce code s'inspire énormément de 
// "Terminal is All You Need" par "Tsoding"
// cf : "https://www.youtube.com/watch?v=hKXsGZGeOic"

// le but est de dessiner un triangle arc en ciel qui tourne

int main(){

    int scale = 2;
    int width = 20*scale;
    int height = 10*scale;

    // couleur des 3 points de notre triangle 
    int r1 = 255, g1 = 0  , b1 = 0  ;
    int r2 = 0  , g2 = 255, b2 = 0  ;
    int r3 = 0  , g3 = 0  , b3 = 255;

    // rotation d'un triangle de "step" rad => symetrie
    float step = 2*M_PI/3;
    // petite variation pour tourner progressivement le triangle
    float angle = 0.0;

    for (;;) {
        printf("\e[2J"); // clear screen
        printf("\e[?2026h"); // stop redrawing screen // dont work ?

        // coordonnée des 3 points
        // remarquez que (x2,y2) et (x3,y3) s'obtiennent par une rotation de 2PI/3 et 4PI/3 rad
        float x1 = cosf(angle + step*0)*width *0.5 + width *0.5, x2 = cosf(angle + step*1)*width *0.5 + width *0.5, x3 = cosf(angle + step*2)*width *0.5 + width *0.5;
        float y1 = sinf(angle + step*0)*height*0.5 + height*0.5, y2 = sinf(angle + step*1)*height*0.5 + height*0.5, y3 = sinf(angle + step*2)*height*0.5 + height*0.5;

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
        float det = (x1-x3)*(y2-y3) - (y1-y3)*(x2-x3); 
        // est non nul
        assert(det != 0); // normallement ce sera toujours le cas
        // dans ce cas 
        // A^{-1} = ((y2-y3) (x2-x3))
        //          ((x1-x3) (y1-y3))
        // et U = A^{-1}B ...
        
        for (int y = 0; y < height ; ++y) {
            for (int x = 0; x < width; ++x){
                
                // ... U =
                float u1 = (y2-y3)*(x-x3)/det - (x2-x3)*(y-y3)/det;
                float u2 = (x1-x3)*(y-y3)/det - (y1-y3)*(x-x3)/det;
                // recall u3 + u2 + u1 = 1
                float u3 = 1 - u1 - u2;

                // notre point p est dans le triangle ssi les distances u1/2/3 sont positives et < à 1
                if (!(u1>=0 && u2>=0 && u3>=0 && u1 <= 1.0 && u2 <= 1.0 && u3 <= 1.0)){
                    printf(" ");
                    continue;
                }
                
                int r = (u1)*r1 + (u2)*r2 + (u3)*r3;
                int g = (u1)*g1 + (u2)*g2 + (u3)*g3; 
                int b = (u1)*b1 + (u2)*b2 + (u3)*b3;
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