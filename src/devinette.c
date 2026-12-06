#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#ifdef __EMSCRIPTEN__
#include<emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif

typedef struct Noeud
{
    int valeur;
    struct Noeud *gauche;
    struct Noeud *droite;
}Noeud;

Noeud *inserer(Noeud *racine,int x)
{
    if(racine==NULL)
    {
        Noeud *n=malloc(sizeof(Noeud));
        if(n==NULL)
        {
            return NULL;
        }
        n->valeur=x;
        n->gauche=NULL;
        n->droite=NULL;
        return n;
    }
    if(x<racine->valeur)
    {
        racine->gauche=inserer(racine->gauche,x);
    }
    else if(x>racine->valeur)
    {
        racine->droite=inserer(racine->droite,x);
    }
    return racine;
}

Noeud *rechercher(Noeud *racine,int x)
{
    if(racine==NULL||racine->valeur==x)
    {
        return racine;
    }
    if(x<racine->valeur)
    {
        return rechercher(racine->gauche,x);
    }
    return rechercher(racine->droite,x);
}

int compter(Noeud *racine)
{
    if(racine==NULL)
    {
        return 0;
    }
    return 1+compter(racine->gauche)+compter(racine->droite);
}

void liberer(Noeud *racine)
{
    if(racine!=NULL)
    {
        liberer(racine->gauche);
        liberer(racine->droite);
        free(racine);
    }
}

static Noeud *arbre=NULL;
static int secret=0;
static int fini=1;
static int hist[1000];
static int nh=0;

static void parcourir(Noeud *r)
{
    if(r!=NULL)
    {
        parcourir(r->gauche);
        hist[nh]=r->valeur;
        nh++;

        parcourir(r->droite);
    }
}

EXPORT int score_devinette(int nbr_essai)
{
    if(nbr_essai<=0)
    {
        return 0;
    }
    int pts=110-(nbr_essai*10);
    if(pts<10)
    {
        return 10;
    }
    else
    {
        return pts;
    }
}

EXPORT int dv_demarrer(int graine)
{
    liberer(arbre);
    arbre=NULL;
    nh=0;
    srand(graine);
    secret=rand()%1000+1;
    fini=0;
    return 1;
}

EXPORT int dv_essai(int p)
{
    if(fini||p<1||p>1000)
    {
        return -1;
    }
    if(rechercher(arbre,p)!=NULL)
    {
        return -2;
    }
    arbre=inserer(arbre,p);
    nh=0;
    parcourir(arbre);
    if(p<secret)
    {
        return 0;
    }
    if(p>secret)
    {
        return 1;
    }
    fini=1;
    return 2;
}

EXPORT int dv_nb_essais(void)
{
    return compter(arbre);
}

EXPORT int dv_historique(int i)
{
    if(i<0||i>=nh)
    {
        return -1;
    }
    return hist[i];
}

#ifndef __EMSCRIPTEN__
int main(void)
{
    int p,r;
    dv_demarrer((int)time(NULL));
    printf("===== DEVINE LE NOMBRE =====\n");
    printf("Trouve le nombre entre 1 et 1000 !\n");
    do
    {
        printf("\nTa proposition : ");
        if(scanf("%d",&p)!=1)
        {
            printf("Entree invalide !\n");
            liberer(arbre);
            return 1;
        }
        r=dv_essai(p);
        if(r==-1)
        {
            printf("Choisis un nombre entre 1 et 1000.\n");
        }
        else if(r==-2)
        {
            printf("Tu as deja propose ce nombre !\n");
        }
        else if(r==0)
        {
            printf("Trop petit !\n");
        }
        else if(r==1)
        {
            printf("Trop grand !\n");
        }
        else
        {
            printf("Bravo ! Tu as trouve le nombre !\n");
        }
    }
    while(r!=2);
    printf("\nNombre de tentatives : %d\n",dv_nb_essais());
    printf("Historique des propositions (ordre croissant) : ");
    for(int i=0;i<dv_nb_essais();i++)
    {
        printf("%d ",dv_historique(i));
    }
    printf("\n");
    liberer(arbre);
    return 0;
}
#endif