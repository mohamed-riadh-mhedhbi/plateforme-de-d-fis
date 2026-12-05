#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#ifdef __EMSCRIPTEN__
#include<emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif

#define MAX_NOMBRES 1000

static int nombres[MAX_NOMBRES];
static int nbr_act=0;
static int cible=0;
static unsigned int compteur_graine=1;

static int compter_occurrences(const int t[],int n,int x)
{
    int cnt=0;
    for(int i=0;i<n;i++)
    {
        if(t[i]==x)
        {
            cnt++;
        }
    }
    return cnt;
}

static int exist(const int t[],int n,int x)
{
    return compter_occurrences(t,n,x)>0;
}

EXPORT int score_compte(int nbr_essai)
{
    if(nbr_essai<=0)
    {
        return 0;
    }
    return 100/nbr_essai;
}

EXPORT void init_jeu(int graine)
{
    srand(graine^time(NULL));
    nbr_act=6;
    for(int i=0;i<5;i++)
    {
        nombres[i]=1+rand()%10;
    }
    nombres[5]=25*(1+rand()%4);
    cible=50+rand()%200;
}

EXPORT int get_cible(void)
{
    return cible;
}

EXPORT int get_nbr_act(void)
{
    return nbr_act;
}

EXPORT int get_nombre(int ind)
{
    if(ind>=0&&ind<nbr_act)
    {
        return nombres[ind];
    }
    return -1;
}

EXPORT int est_gagne(void)
{
    return exist(nombres,nbr_act,cible);
}

EXPORT int jouer_coup(int choix1,int choix2,int op)
{
    if(nbr_act>=MAX_NOMBRES)
    {
        return -4;
    }
    if(!exist(nombres,nbr_act,choix1)||!exist(nombres,nbr_act,choix2))
    {
        return -1;
    }
    int resultat=0;
    if(op=='+')
    {
        resultat=choix1+choix2;
    }
    else if(op=='-')
    {
        resultat=choix1-choix2;
    }
    else if(op=='*')
    {
        resultat=choix1*choix2;
    }
    else if(op=='/')
    {
        if(choix2==0||choix1%choix2!=0)
        {
            return -2;
        }
        resultat=choix1/choix2;
    }
    else
    {
        return -3;
    }
    nombres[nbr_act]=resultat;
    nbr_act++;
    return resultat;
}

#ifndef __EMSCRIPTEN__
static void afficher_nombres(void)
{
    printf("Nombres disponibles : ");
    for(int i=0;i<get_nbr_act();i++)
    {
        printf("%d ",get_nombre(i));
    }
    printf("\n");
}

int main(void)
{
    int nbr_essai=0;
    int a,b,r,lu,c;
    char op;
    init_jeu(time(NULL));
    printf("===== LE COMPTE EST BON =====\n");
    printf("Cible : %d\n",get_cible());
    while(!est_gagne())
    {
        afficher_nombres();
        printf("Premier nombre : ");
        lu=scanf("%d",&a);
        if(lu==EOF)
        {
            return 0;
        }
        if(lu!=1)
        {
            printf("Entree non valide.\n");
            while((c=getchar())!='\n'&&c!=EOF);
            continue;
        }
        printf("Deuxieme nombre : ");
        lu=scanf("%d",&b);
        if(lu==EOF)
        {
            return 0;
        }
        if(lu!=1)
        {
            printf("Entree non valide.\n");
            while((c=getchar())!='\n'&&c!=EOF);
            continue;
        }
        printf("Operation (+ - * /) : ");
        if(scanf(" %c",&op)!=1)
        {
            return 0;
        }
        while((c=getchar())!='\n'&&c!=EOF);
        int avant=get_nbr_act();
        r=jouer_coup(a,b,op);
        if(get_nbr_act()==avant)
        {
            if(r==-1)
            {
                printf("Ces nombres ne sont pas disponibles.\n");
            }
            else if(r==-2)
            {
                printf("Division impossible (resultat non entier ou division par 0).\n");
            }
            else if(r==-3)
            {
                printf("Operation inconnue : utilisez + - * /\n");
            }
            else
            {
                printf("Plus de place pour de nouveaux nombres.\n");
            }
            continue;
        }
        nbr_essai++;
        printf("%d %c %d = %d\n",a,op,b,r);
    }
    printf("Bravo ! Cible %d atteinte en %d coup(s). Score : %d\n",get_cible(),nbr_essai,score_compte(nbr_essai));
    return 0;
}

#endif