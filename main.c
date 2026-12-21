#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ce code s'inspire énormément de 
// "Terminal is All You Need" par "Tsoding"
// cf : "https://www.youtube.com/watch?v=hKXsGZGeOic"

// le but est de dessiner un triangle arc en ciel qui tourne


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

    int n = 5;

    int scale = 3;
    int width = 20*scale;
    int height = 10*scale;

    printf("\e[2J"); // clear screen


    // on tire une couleur au hasard pour chacun des points du polygone
    RGB coolor_points[n];
    srand(time(NULL));
    for (int indice = 0; indice < n; ++indice ){
        RGB coolor_point;
        coolor_point.r = rand() % (255 + 1);
        coolor_point.g = rand() % (255 + 1);
        coolor_point.b = rand() % (255 + 1);  
        coolor_points[indice] = coolor_point;
    }

    // rotation d'un n-polygone de "step" rad => symetrie
    float step = (float) 2*M_PI/n;
    // petite variation pour tourner progressivement la forme
    float angle = 0.0;

    // 1 tour = 1 frame
    for (;;) {
        
        printf("\033[H"); // positionne le curseur dans le coin gauche => réécrit l'img à chaque frame
        
        char s[100000] = ""; // buffer la sortie pour faire un seul printf par frame

        // coordonée des n points
        // vive la trigo
        Point points[n];
        for (int indice =0; indice < n; ++indice){
            Point pi;
            // remarquez la petite perturbation qu'ajoute angle à chaque points (1 rotation de "step" rad plus loin que le précédent)
            pi.x = cosf(angle + step*indice)*width *0.5 + width *0.5;
            pi.y = sinf(angle + step*indice)*height*0.5 + height*0.5;
            points[indice] = pi;
        }

        // pour chaque point ...
        for (int y = 0; y < height ; ++y) {
            for (int x = 0; x < width; ++x){

                int pass = 0;
                float weight[n];
                float theta[n];
                int r = 0, g = 0, b = 0;
                float d[n];

                // ... est ce qu'il est dans ma forme ?

                // déja est ce qu'il est confondu avec un point du polygone 
                // ie sa distance est nul
                for (int indice = 0; indice < n; ++indice){
                    d[indice] = sqrt(pow(points[indice].x - x,2)+pow(points[indice].y - y,2));
                    if (fabsf(d[indice]) < 1e-6f) {
                        // si oui alors on a pas à s'embéter plus que ça 
                        // il est de la même couleur
                        // ciao, neeeext
                        r = coolor_points[indice].r ;
                        g = coolor_points[indice].g ;
                        b = coolor_points[indice].b ;
                        pass = 1;
                    }
                }

                if (pass == 1){
                    char s1[32];
                    snprintf(s1, sizeof(s1), "\033[38;2;%d;%d;%dm█",r,g,b) ;
                    strcat(s,s1);
                    continue;
                }

                // si c'est un point de mon polygone différent des canoniques
                // alors il est "à gauche" de chaque arête prise dans le sens antihoraire (= trigonométrique) 
                // donc on calcul le det de l'angle ([Pi,Pi+1], [Pi,P]) est on observe son signe
                for (int indice = 0; indice < n; ++indice){
                    float det = (points[(indice + 1)%n].x - points[indice].x) *
                                (y - points[indice].y) - 
                                (points[(indice + 1)%n].y - points[indice].y) *
                                (x - points[indice].x);

                    if (fabsf(det) < 1e-6f) {
                        // det nul donc vecteur colinéaire
                        // soit (x,y) est sur l'arrête, soit il est plus loins que les points
                        // et on a déjà traiter l'égalité
                        // il faut observer le ratio lambda entre la taille des 2 vecteurs
                        // s'il est compris entre 0 et 1, c'est un point de l'arête
                        float lambda = (points[(indice + 1)%n].x - points[indice].x) / (x - points[indice].x); 
                        if ((lambda >= 0 - 1e-6f  && lambda <= 1 + 1e-6f)) {
                            pass = 1;
                            r = 255;
                            g = 255;
                            b = 255;
                            break;
                        } else {
                            // sinon c'est un point extérieur, on passe notre chemin
                            pass = 2;
                            break;
                        }
                    }
                    if (det < 0) {
                        // point ext directe sans discuter
                        pass = 2;
                        break;
                    }
                }

                if (pass == 1){
                    char s1[32];
                    snprintf(s1, sizeof(s1), "\033[38;2;%d;%d;%dm█",r,g,b) ;
                    strcat(s,s1);
                    continue;
                }
                if (pass == 2){
                    char s1[] = " ";
                    strcat(s,s1);
                    continue;
                }

                // passé ce moment, on sait que (x,y) est un point intérieur du polygone

                // let theta[i] = angle entre pi - p et pi+1 - p
                // s'il n'est pas bien définie, on crie au secours 
                for (int indice =0 ; indice < n ; ++indice ){
                    Point u; u.x = points[indice].x - x; u.y = points[indice].y - y;
                    Point v; v.x = points[(indice + 1) % n].x - x; v.y = points[(indice + 1) % n].y - y;
                    // scalar product
                    float scl = u.x * v.x + u.y * v.y;
                    // norme 
                    float nu = sqrt(pow(u.x,2) + pow(u.y,2));
                    float nv = sqrt(pow(v.x,2) + pow(v.y,2));
                    // on a cos(theta) = division du scalar product par le produit des normes
                    float t = scl / (nu*nv);
                    if (!(t >= -1 && t <= 1)){
                        pass=1;
                        break;
                    } else {
                        theta[indice] = acos(t);
                        if (fabsf((float)(theta[indice] - M_PI)) < 1e-6f || fabsf( (float)(theta[indice] + M_PI)) < 1e-6f) {
                            // theta[indice] trop proche de val absolu de pi 
                            // or on a besoin de tan(theta[indice]/2) et tan(pi/2) est indéfini
                            pass=1; break;
                        } 
                    }
                }

                if (pass == 1) {
                    char s1[32];
                    snprintf(s1, sizeof(s1), "\033[38;2;%d;%d;%dm█",255,255,255) ;
                    strcat(s,s1);
                    continue;
                }

                // mean coordinate value (en vrai j'ai pas tout compris)
                // mais le but est d'associer une certaine valeurs à P à l'intérieur de mon polygone (qui, magic, est convexe)
                // cette valeur correspond à la quantité de couleur (de r, de g, et de b) que je vais mettre dans mon points.
                // pour obtenir un beau gradiant, cette valeur va dépendre de la couleur des points canoniques
                // et de la distance avec ces points
                for (int indice = 0; indice < n ; ++indice){
                    // wi=tan⁡((θ(i−1)/2)+tan⁡(θi/2)) / di
                    weight[indice] = (tan(theta[(indice - 1 + n) % n] / 2) + tan(theta[indice]/2)) / d[indice];
                }

                // calcule de la moyenne ...
                float sum = 0;
                for (int indice = 0; indice < n ; ++indice){
                    sum += weight[indice];
                }
                
                // ... et normalisation
                for (int indice = 0; indice < n ; ++indice){
                    weight[indice] /= sum;
                    if (!(weight[indice] >= 0 - 1e-6f && weight[indice] <= 1 + 1e-6f)){
                        pass = 1;
                    } 
                }

                if (pass==1){
                    char s1[2];
                    snprintf(s1, sizeof(s1), " ") ;
                    strcat(s,s1);
                    continue;
                }

                for (int i = 0; i < n ;++i) {
                    r += coolor_points[i].r * weight[i];
                    g += coolor_points[i].g * weight[i];
                    b += coolor_points[i].b * weight[i];
                }
                
                // evil dark magic de chararctère d'échappement
                char s1[32];
                snprintf(s1,sizeof(s1),"\033[38;2;%d;%d;%dm█",r,g,b);
                strcat(s,s1);
            }
            char s1[12];
            snprintf(s1,sizeof(s1),"\033[0m\n");
            strcat(s,s1);
        }
        
        printf("%s",s);
        usleep(33 * 1000);
        angle += 0.03;
    }
    return 0;
}