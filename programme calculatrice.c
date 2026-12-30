#include <stdio.h>
#include <math.h>
 #include <complex.h>
/* STRUCTURE POUR LES NOMBRES COMPLEXES*/
typedef struct {
    double re;
    double im;
} Complex;

Complex make_complex(double r, double i) {
    Complex z; z.re = r; z.im = i; return z;
}

void print_complex(Complex z) {
    if (z.im >= 0)
        printf("%.4lf + %.4lfi", z.re, z.im);
    else
        printf("%.4lf - %.4lfi", z.re, -z.im);
}

/* MODIFICATION 1 : Verifier la validite des donnees saisies */

int lire_double(double *x) {
    if (scanf("%lf", x) != 1) {
        printf("Erreur:tape un nombre !\n");
        while (getchar() != '\n');
        return 0;
    }
    return 1;
}

/* EQUATION 1er DEGRE: ax + b = 0*/
void equation_premier_degre() {
    double a, b;
    printf("\n=== equation du premier degre ===\n");
    printf("Entrez a et b : ");
    scanf("%lf %lf", &a, &b);

    if (a == 0) {
        if (b == 0) printf("Infinit� de solutions.\n");
        else printf("Aucune solution.\n");
    } else {
        printf("Solution : x = %.4lf\n", -b / a);
    }
}

/* EQUATION 2nd DEGRE COMPLEXE : ax2 + bx + c = 0*/
void equation_second_degre_complexe() {
    double a, b, c;
    printf("\n=== Equation du second degre(complexe) ===\n");
    printf("Entrez a, b, c : ");
    scanf("%lf %lf %lf", &a, &b, &c);
if (a == 0) {
        printf("Ce n'est pas une equation du second degre.\n");
        return;
    }
    double delta = b*b - 4*a*c;

    if (delta >= 0) {
        double x1 = (-b + sqrt(delta)) / (2*a);
        double x2 = (-b - sqrt(delta)) / (2*a);
        printf("Solutions r�elles : x1 = %.4lf, x2 = %.4lf\n", x1, x2);
    } else {
        double re = -b / (2*a);
        double im = sqrt(-delta) / (2*a);
        printf("Solutions complexes :\n");
        printf("x1 = "); print_complex(make_complex(re, im)); printf("\n");
        printf("x2 = "); print_complex(make_complex(re, -im)); printf("\n");
    }
}

/*EQUATION 3e DEGRE COMPLEXE : ax3 + bx2 + cx + d = 0*/
void equation_troisieme_degre_complexe() {
    double a, b, c, d;
    printf("\n=== equation du troisieme degre (complexe) ===\n");
    printf("Entrez a, b, c, d : ");
    scanf("%lf %lf %lf %lf", &a, &b, &c, &d);

    if (a == 0) {
        printf("Ce n'est pas une equation du troisieme degre.\n");
        return;
    }

    double A = b / a;
    double B = c / a;
    double C = d / a;

    double p = B - A*A/3.0;
    double q = 2*A*A*A/27.0 - A*B/3.0 + C;

    double D = (q*q)/4.0 + (p*p*p)/27.0;

    printf("Discriminant : %.4lf\n", D);

    if (D > 0) {
        double u = cbrt(-q/2 + sqrt(D));
        double v = cbrt(-q/2 - sqrt(D));
        double x1 = u + v - A/3;

        Complex x2 = make_complex(-(u+v)/2 - A/3, (u - v)*sqrt(3)/2);
        Complex x3 = make_complex(-(u+v)/2 - A/3, -(u - v)*sqrt(3)/2);

        printf("Une solution r�elle : x1 = %.4lf\n", x1);
        printf("Deux solutions complexes :\n");
        printf("x2 = "); print_complex(x2); printf("\n");
        printf("x3 = "); print_complex(x3); printf("\n");

    } else if (D == 0) {
        double u = cbrt(-q/2);
        double x1 = 2*u - A/3;
        double x2 = -u - A/3;

        printf("Solutions r�elles multiples :\n");
        printf("x1 = %.4lf\n", x1);
        printf("x2 = %.4lf\n", x2);
        printf("x3 = %.4lf\n", x2);

    } else {
        double r = sqrt(-p*p*p/27);
        double phi = acos(-q/(2*r));
        double t = 2*cbrt(r);

        double x1 = t*cos(phi/3) - A/3;
        double x2 = t*cos((phi+2*M_PI)/3) - A/3;
        double x3 = t*cos((phi+4*M_PI)/3) - A/3;

        printf("Trois solutions reelles :\n");
        printf("x1 = %.4lf\n", x1);
        printf("x2 = %.4lf\n", x2);
        printf("x3 = %.4lf\n", x3);
    }
}

/*
   SYSTeME 2x2
    */
void systeme_2x2() {
    double a,b,c,d,e,f;
    printf("\n=== Systeme 2x2 ===\n");
    printf("Entrez a b c d e f : ");
    scanf("%lf %lf %lf %lf %lf %lf", &a,&b,&c,&d,&e,&f);

    double D = a*e - b*d;
    if (D == 0) printf("Pas de solution unique.\n");
    else printf("x = %.4lf, y = %.4lf\n", (c*e - b*f)/D, (a*f - c*d)/D);
}

/*
   SYSTEME 3x3 (Cramer)
   */
void systeme_3x3() {
    double a1,b1,c1,d1;
    double a2,b2,c2,d2;
    double a3,b3,c3,d3;

    printf("\n=== Systeme 3x3 ===\n");
    printf("Entrez a1 b1 c1 d1 : ");
    scanf("%lf %lf %lf %lf", &a1,&b1,&c1,&d1);
    printf("Entrez a2 b2 c2 d2 : ");
    scanf("%lf %lf %lf %lf", &a2,&b2,&c2,&d2);
    printf("Entrez a3 b3 c3 d3 : ");
    scanf("%lf %lf %lf %lf", &a3,&b3,&c3,&d3);

    double D =
        a1*(b2*c3 - b3*c2) -
        b1*(a2*c3 - a3*c2) +
        c1*(a2*b3 - a3*b2);

    if (D == 0) {
        printf("Pas de solution unique.\n");
        return;
    }

    double Dx =
        d1*(b2*c3 - b3*c2) -
        b1*(d2*c3 - d3*c2) +
        c1*(d2*b3 - d3*b2);

    double Dy =
        a1*(d2*c3 - d3*c2) -
        d1*(a2*c3 - a3*c2) +
        c1*(a2*d3 - a3*d2);

    double Dz =
        a1*(b2*d3 - b3*d2) -
        b1*(a2*d3 - a3*d2) +
        d1*(a2*b3 - a3*b2);

    printf("x = %.4lf, y = %.4lf, z = %.4lf\n", Dx/D, Dy/D, Dz/D);
}

/*
   MENU PRINCIPAL
    */
int main() {
    int choix;

    do {
        printf("\n=== MENU ===\n");
        printf("1. equation du premier degre\n");
        printf("2. equation du second degre complexe\n");
        printf("3. equation du troisieme degre complexe\n");
        printf("4. Systeme 2x2\n");
        printf("5. Systeme 3x3\n");
        printf("6. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);


        /* MODIFICATION 1 : Verifier la saisie du choix */
        if (scanf("%d", &choix) != 1) {
            printf("Erreur : tape un nombre !\n");
            while (getchar() != '\n');
            choix = -1;
            continue;
        }

        switch (choix) {
            case 1: equation_premier_degre(); break;
            case 2: equation_second_degre_complexe(); break;
            case 3: equation_troisieme_degre_complexe(); break;
            case 4: systeme_2x2(); break;
            case 5: systeme_3x3(); break;
            case 6: printf("Au revoir.\n"); break;
            default: printf("Choix invalide.\n");
        }

    } while (choix != 6);

    return 0;
}
