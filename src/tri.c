
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
 
#ifdef __EMSCRIPTEN__
#include<emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif
 
typedef struct element
{
    int val;
    struct element *suivant;
}element;
 
element* ajouterDebut(element* liste,int valeur)
{
    element* nouveau=malloc(sizeof(element));
    nouveau->val=valeur;
    nouveau->suivant=liste;
    return nouveau;
}
 
element* ajouterFin(element* liste,int valeur)
{
    element* nouveau=malloc(sizeof(element));
    nouveau->val=valeur;
    nouveau->suivant=NULL;
    if(liste==NULL)
    {
        return nouveau;
    }
    else
    {
        element* tempo=liste;
        while(tempo->suivant!=NULL)
        {
            tempo=tempo->suivant;
        }
        tempo->suivant=nouveau;
        return liste;
    }
}
 
typedef element* stack;
typedef element* queue;
 
int pile_is_empty(stack s)
{
    return s==NULL;
}
 
int pile_size(stack s)
{
    int n=0;
    while(s!=NULL)
    {
        n++;
        s=s->suivant;
    }
    return n;
}
 
void pile_push(stack* s,int v)
{
    *s=ajouterDebut(*s,v);
}
 
int pile_pop(stack* s)
{
    if(pile_is_empty(*s))
    {
        printf("Erreur : la pile est vide.\n");
        return -1;
    }
    element* tempo=*s;
    int v=tempo->val;
    *s=tempo->suivant;
    free(tempo);
    return v;
}
 
int pile_top(stack s)
{
    if(pile_is_empty(s))
    {
        printf("Erreur : la pile est vide.\n");
        return -1;
    }
    return s->val;
}
 
int file_is_empty(queue q)
{
    return q==NULL;
}
 
int file_size(queue q)
{
    int n=0;
    while(q!=NULL)
    {
        n++;
        q=q->suivant;
    }
    return n;
}
 
void file_send(queue* q,int v)
{
    *q=ajouterFin(*q,v);
}
 
int file_receive(queue* q)
{
    if(file_is_empty(*q))
    {
        printf("Erreur : la file est vide.\n");
        return -1;
    }
    element* tempo=*q;
    int v=tempo->val;
    *q=tempo->suivant;
    free(tempo);
    return v;
}
 
int file_front(queue q)
{
    if(file_is_empty(q))
    {
        printf("Erreur : la file est vide.\n");
        return -1;
    }
    return q->val;
}
 
int score_tri(int nbr_essai,int niveau)
{
    if(nbr_essai<=0)
    {
        return 0;
    }
    int score=0;
    if(niveau==1)
    {
        score=100;
    }
    else if(niveau==2)
    {
        score=300;
    }
    return score/nbr_essai;
}
 
static int tab[10];
static int niveau=0;
static int nb_echanges=0;
 
EXPORT int choisir_difficultes(int n)
{
    if(n!=1&&n!=2)
    {
        return -1;
    }
    else
    {
        return n;
    }
}
 
void tri_bulle(int T[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(T[j]>T[j+1])
            {
                int x=T[j];
                T[j]=T[j+1];
                T[j+1]=x;
            }
        }
    }
}
 
void tri_specifique(int tf[],int t[],int n)
{
    int tab_p[n];
    int tab_i[n];
    int comp_p=0;
    int comp_i=0;
    stack p=NULL;
    queue f=NULL;
    for(int k=0;k<n;k++)
    {
        if(t[k]%2==0)
        {
            tab_p[comp_p]=t[k];
            comp_p++;
        }
        else
        {
            tab_i[comp_i]=t[k];
            comp_i++;
        }
    }
    tri_bulle(tab_p,comp_p);
    tri_bulle(tab_i,comp_i);
    for(int l=0;l<comp_p;l++)
    {
        file_send(&f,tab_p[l]);
    }
    for(int s=0;s<comp_i;s++)
    {
        pile_push(&p,tab_i[s]);
    }
    int g=0;
    while(g<n)
    {
        if(pile_is_empty(p))
        {
            tf[g]=file_receive(&f);
        }
        else if(file_is_empty(f))
        {
            tf[g]=pile_pop(&p);
        }
        else if(g%2==0)
        {
            tf[g]=file_receive(&f);
        }
        else
        {
            tf[g]=pile_pop(&p);
        }
        g++;
    }
}
 
int tabs_egaux(int t[],int v[],int n)
{
    int test=1;
    int d=0;
    while(d<n&&test==1)
    {
        if(t[d]!=v[d])
        {
            test=0;
        }
        d++;
    }
    return test;
}
 
EXPORT int demarrer2(int niveau,int t[])
{
    int d=choisir_difficultes(niveau);
    if(d==-1)
    {
        return -1;
    }
    int valeur;
    for(int j=0;j<10;j++)
    {
        valeur=rand()%101;
        t[j]=valeur;
    }
    return d;
}
 
EXPORT int essai(int t[],int pos1,int pos2)
{
    if(pos1>=10||pos1<0||pos2>=10||pos2<0)
    {
        return -1;
    }
    int x;
    x=t[pos1];
    t[pos1]=t[pos2];
    t[pos2]=x;
    return 1;
}
 
static int ref[10];
static int fini=1;
 
EXPORT int tri_demarrer(int niv,int graine)
{
    int d=choisir_difficultes(niv);
    if(d==-1)
    {
        return -1;
    }
    srand(graine);
    int t[10];
    do
    {
        for(int j=0;j<10;j++)
        {
            t[j]=rand()%101;
        }
        if(d==1)
        {
            for(int q=0;q<10;q++)
            {
                ref[q]=t[q];
            }
            tri_bulle(ref,10);
        }
        else
        {
            tri_specifique(ref,t,10);
        }
    }
    while(tabs_egaux(t,ref,10));
    for(int q=0;q<10;q++)
    {
        tab[q]=t[q];
    }
    niveau=d;
    nb_echanges=0;
    fini=0;
    return d;
}
 
EXPORT int tri_valeur(int i)
{
    if(i<0||i>=10)
    {
        return -1;
    }
    return tab[i];
}
 
EXPORT int tri_echanger(int i,int j)
{
    if(fini||i<0||i>=10||j<0||j>=10)
    {
        return -1;
    }
    int x=tab[i];
    tab[i]=tab[j];
    tab[j]=x;
    nb_echanges++;
    if(tabs_egaux(tab,ref,10))
    {
        fini=1;
        return 1;
    }
    return 0;
}
 
EXPORT int tri_nb_echanges(void)
{
    return nb_echanges;
}
 
EXPORT int tri_score(void)
{
    if(nb_echanges>0)
    {
        return 500/nb_echanges;
    }
    else
    {
        return 0;
    }
}
 
#ifndef __EMSCRIPTEN__
static int lire_difficultes(void)
{
    while(1)
    {
        printf("choisir le niveau de difficulté:     1:normal    2:Impossible");
        int r;
        int n;
        int clear;
        r=scanf("%d",&n);
        if(r==EOF)
        {
            return -1;
        }
        if(r==1&&choisir_difficultes(n)!=-1)
        {
            return n;
        }
        printf("Entrée invalide.\n");
        while((clear=getchar())!='\n'&&clear!=EOF);
    }
}
 
static void afficher(int t[],int n)
{
    for(int i=0;i<n;i++)
    {
        printf("%d ",t[i]);
    }
    printf("\n");
}
 
int main(void)
{
    srand(time(NULL));
    int t[10];
    int tf[10];
    int d=demarrer2(lire_difficultes(),t);
    int v[10];
    int compteur=0;
    for(int q=0;q<10;q++)
    {
        v[q]=t[q];
    }
    if(d==-1)
    {
        printf("Niveau invalide.\n");
        return 0;
    }
    if(d==1)
    {
        tri_specifique(tf,t,10);
        tri_bulle(tf,10);
    }
    else if(d==2)
    {
        tri_specifique(tf,t,10);
    }
    int pos1;
    int pos2;
    int r;
    printf("saisir les deux position a permuter");
    while(1)
    {
        afficher(v,10);
        if(scanf("%d",&pos1)!=1||scanf("%d",&pos2)!=1)
        {
            int ch;
            while((ch=getchar())!='\n'&&ch!=EOF);
            if(ch==EOF)
            {
                return 0;
            }
            printf("Entree non valide.\n");
            continue;
        }
        r=essai(v,pos1,pos2);
        if(r==-1)
        {
            printf("Entree non valide.\n");
            continue;
        }
        compteur++;
        if(tabs_egaux(v,tf,10))
        {
            break;
        }
        printf("Votre tableau n'est pas encore triée\n");
    }
    printf("Bravo !\n");
    printf("votre score est %d",500/compteur);
    return 0;
}
#endif