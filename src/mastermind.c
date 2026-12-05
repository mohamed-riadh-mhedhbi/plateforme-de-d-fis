#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif

static int length=0;
static int v_ref[5];

EXPORT int choisir_difficultes(int n)
{
    if(n!=1 && n!=2 && n!=3)
    {
        return -1;
    }
    else
    {
        return n;
    }
}

EXPORT int demarrer(int niveau)
{
    int d=choisir_difficultes(niveau);
    if(d==-1)
    {
        return -1;
    }
    int nbr=0;
    if(d==1)
    {
        nbr=307;length=3;
    }
    else if(d==2)
    {
        nbr=4949;length=4;
    }
    else if(d==3)
    {
        nbr=70100;length=5;
    }
    for(int c=0;c<length;c++)
    {
        v_ref[c]=((nbr%(int)pow(10,c+1))/(int)pow(10,c));
    }
    return length;
}

EXPORT int essai(int guess)
{
    if(length==0||guess<0||guess>=(int)pow(10,length))
    {
        return -1;
    }
    int bonne_pos=0,mauv_pos=0;
    int v[5];
    int u_ref[5]={0},u_v[5]={0};
    for(int c=0;c<length;c++)
    {
        v[c]=((guess%(int)pow(10,c+1))/(int)pow(10,c));
    }
    for(int k=0;k<length;k++)
    {
        if(v[k]==v_ref[k])
        {
            bonne_pos++;
            u_ref[k]=1;
            u_v[k]=1;
        }
    }
    for(int k=0;k<length;k++)
    {
        if(u_v[k])continue;
        for(int j=0;j<length;j++)
        {
            if(!u_ref[j]&&v[k]==v_ref[j])
            {
                mauv_pos++;
                u_ref[j]=1;
                break;
            }
        }
    }
    return bonne_pos*10+mauv_pos;
}
EXPORT int score_mastermind(int nbr_essai, int niveau)
{
    if (nbr_essai<=0)
    {
        return 0;
    }
    int score=0;
    if (niveau==1)
    {
        score=100;
    }
    else if (niveau==2)
    {
        score = 200;
    }
    else if (niveau==3)
    {
        score=300;
    }
    else
    {
        return 0;
    }
    return score/nbr_essai;
}

#ifndef __EMSCRIPTEN__
static int lire_difficultés(void)
{
    while(1)
    {
        printf("choisir le niveau de difficulté:     1:facile    2:moyen     3:difficile");
        int r;
        int n;
        int clear;
        r=scanf("%d",&n);
        if (r== EOF)
        {
            return -1;
        }
        if (r==1 && choisir_difficultes(n)!=-1)
        {
            return n;
        }
        printf("Entrée invalide.\n");
        while ((clear=getchar())!='\n'&& clear!=EOF);
    }
}

int main()
{
    int len=demarrer(lire_difficultés());
    if(len==-1)
    {
        printf("Niveau invalide.\n");return 0;
    }
    int guess,r;
    printf("Saisir votre essai");
    while(1)
    {
        if(scanf("%d",&guess)!=1)
        {
            int ch;
            while((ch=getchar())!='\n'&&ch!=EOF);
            if(ch==EOF)
            {
                return 0;
            }
            printf("Entree non valide.\n");
        }
        else
        {
            r=essai(guess);
            if(r==-1)
            {
                printf("Entree non valide.\n");
            }
            else
            {
                printf("vous avez %d entier exacte a une position exacte et %d entier exacte a position non exacte .\n",r/10,r%10);
                if(r/10==len)
                {
                    break;
                }
            }
        }
    }
}
#endif
