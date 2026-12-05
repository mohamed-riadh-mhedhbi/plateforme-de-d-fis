#include<stdio.h>
#include<string.h>

#ifdef __EMSCRIPTEN__
#include<emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif

#define LIGNES 6
#define COLONNES 7

char grille[LIGNES][COLONNES]=
{
    {'D','.','#','.','.','.','.'},
    {'.','#','#','.','.','#','.'},
    {'.','.','.','.','.','#','.'},
    {'#','#','.','#','.','.','.'},
    {'.','.','.','.','.','#','.'},
    {'.','#','#','.','.','.','A'}
};

int robot_l=0;
int robot_c=0;

EXPORT int score_grille(int res)
{
    if (res==1)
    {
        return 100;
    }
    else
    {
        return 0;
    }
}

EXPORT void reset_robot()
{
    robot_l=0;
    robot_c=0;
}

EXPORT int get_robot_l()
{
    return robot_l;
}

EXPORT int get_robot_c()
{
    return robot_c;
}

EXPORT char get_case(int l,int c)
{
    if(l>=0&&l<LIGNES&&c>=0&&c<COLONNES)
    {
        return grille[l][c];
    }
    return '#';
}

EXPORT const char* get_solution()
{
    return "SSEEEESSSEE";
}

EXPORT int tester_chemin(const char* mouvements)
{
    reset_robot();
    int len=(int)strlen(mouvements);

    for(int i=0;i<len;i++)
    {
        char m=mouvements[i];
        int nl=robot_l;
        int nc=robot_c;

        if(m=='N')
        {
            nl--;
        }
        else if(m=='S')
        {
            nl++;
        }
        else if(m=='E')
        {
            nc++;
        }
        else if(m=='W')
        {
            nc--;
        }
        else
        {
            return -3;
        }

        if(nl<0||nl>=LIGNES||nc<0||nc>=COLONNES)
        {
            return -1;
        }
        if(grille[nl][nc]=='#')
        {
            return -2;
        }

        robot_l=nl;
        robot_c=nc;
    }

    if(grille[robot_l][robot_c]=='A')
    {
        return 1;
    }
    return 0;
}

#ifndef __EMSCRIPTEN__
int main()
{
    char saisie[200];

    printf("=== COURSE DE ROBOTS ===\n");
    printf("Entrez votre sequence (N, S, E, W) : ");
    if(scanf("%199s",saisie)!=1)return 0;

    int res=tester_chemin(saisie);

    if(res==1)
    {
        printf("Bravo ! Vous avez gagne !\n");
    }
    else if(res==-1)
    {
        printf("Perdu : le robot est sorti de la grille.\n");
    }
    else if(res==-2)
    {
        printf("Perdu : le robot a touche un mur.\n");
    }
    else if(res==-3)
    {
        printf("Perdu : mouvement invalide (utilisez uniquement N, S, E, W).\n");
    }
    else
    {
        printf("Perdu : le robot n'a pas atteint l'arrivee (position finale : %d, %d).\n",robot_l,robot_c);
    }

    printf("Chemin le plus court : %s\n",get_solution());
    return 0;
}
#endif