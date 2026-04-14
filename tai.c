#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include "limace.h"
#include "tai.h"

#define DEBOGAGE

#ifdef DEBOGAGE
#define DEBUG fprintf(stderr,"Fichier %s, ligne %d\n",__FILE__,__LINE__);
#else
#define DEBUG
#endif

#define AFAIRE(ValeurRetour) \
  fprintf(stderr,"--> Fichier %s, ligne %d, corps de la fonction %s à écrire.\n",\
          __FILE__,__LINE__,__func__);\
  return ValeurRetour;  


/*
 * Conversion d'une image couleur en une image de niveaux de gris
 * Entrée : image initiale en couleur
 * Sortie : image de niveaux de gris résultat
 */
Image RGB2Gray(Image Im)
{
  //teste que l'image est bien une image color ou n'est pas vide
  if(ImType(Im) != Color || Im == NULL ){
    return NULL;
  }

  Image  grayImage;
  int nbLig = ImNbRow(Im);
  int nbCol = ImNbCol(Im);
  //alloue de l'espace pour une image en niv de gris
  grayImage=ImAlloc(GrayLevel,nbLig,nbCol);

  //acces a la matrice de niv de gris
  unsigned char **gray;
  gray=ImGetI(grayImage);

  //acces aux matrices des plans R,G,B
  unsigned char **R,**G,**B;
  R=ImGetR(Im);
  G=ImGetG(Im);
  B=ImGetB(Im);
  //parcours de la matrice de l'image
  for(int i = 0; i < nbLig; i++){
    for(int j = 0; j < nbCol; j++){
      gray[i] [j] = round(0.299 * R[i][j] + 0.587 * G[i][j] + 0.114 * B[i] [j]);
    }
  }
  return grayImage;
}


/*
 * Binarisation d'une image de niveaux de gris par seuillage global
 * Entrées : image de niveaux de gris initiale
             seuil (niveau de gris)
 * Sortie : image binaire
 */
Image Binarization(Image Im, unsigned char Threshold)
{
  //on teste que l'image est bien une img de niv de gris ou non null
  if(ImType(Im) != GrayLevel || Im == NULL){
    return NULL;
  }

  int nbLig = ImNbRow(Im);
  int nbCol = ImNbCol(Im);

  //alloue de la place pour une image b&w
  Image imageBinaire = ImAlloc(BitMap,nbLig,nbCol);
  
  //accesseur de la matrice niv de gris
  unsigned char **gray;
  gray=ImGetI(Im);

  //accesseur de la place pour l'image b&w
  unsigned char **binary;
  binary = ImGetI(imageBinaire);
  for(int i = 0; i < nbLig;i++){
    for(int j = 0;j < nbCol;j++){
      if(gray[i][j] < Threshold){
        binary[i][j] = 0;
      } else{
        binary[i][j] = 1;
      }
    }
  }
  return imageBinaire;
}


/*
 * Inversion d'une image
 * Entrée : image initiale (binaire, niveaux de gris ou couleur)
 * Sortie : image résultat
 */
Image Inversion(Image Im)
{
  if(Im == NULL){
    return NULL;
  }
  //recupere les nb de lig et de col de l'image
  int nbLig = ImNbRow(Im);
  int nbCol = ImNbCol(Im);

  //teste si l'image est binaire
  if(ImType(Im) == BitMap){
    //alloue de la place pour une image noir et blanc
    Image binaire = ImAlloc(BitMap,nbLig,nbCol);

    //accesseur de la matrice binaire
    unsigned char **binInit;
    unsigned char ** binNew;

    //recupere l'access a la matrice bin de l'image init
    binInit = ImGetI(Im);
    binNew = ImGetI(binaire);
    for(int i = 0 ; i < nbLig;i++){
      for (int j = 0; j < nbCol; j++){
        if(binInit[i][j] == 1){
          binNew[i][j] = 0;
        } else{
          binNew[i][j] = 1;
        }
      }
    }   
    return binaire;
  } else if(ImType(Im) == GrayLevel){
    //alloue de la place pour une image gray level
    Image gray = ImAlloc(GrayLevel,nbLig,nbCol);

    //accesseur pour image greylevel
    unsigned char ** grayInit;
    unsigned char ** grayNew;

    grayInit = ImGetI(Im);
    grayNew = ImGetI (gray);

    //parcours de l'image 
    for (int i = 0; i < nbLig; i++){
      for (int j = 0; j < nbCol; j++){
        grayNew[i][j]= 255 - grayInit[i][j];
      } 
    }
    return gray;
  } else if(ImType(Im) == Color){
    Image color = ImAlloc(Color,nbLig,nbCol);

    //accesseur des 3 couleurs des images
    unsigned char ** RInit, ** GInit, **BInit;
    unsigned char ** RNew, ** GNew, **BNew;

    RInit = ImGetR(Im);
    GInit = ImGetG(Im);
    BInit = ImGetB(Im);

    RNew = ImGetR(color);
    GNew = ImGetG(color);
    BNew = ImGetB(color);

    
    for(int i = 0; i < nbLig; i++){
      for (int j = 0; j < nbCol; j++){
        RNew[i][j] = round(255 - RInit[i][j]);
        GNew[i][j] = round(255 - GInit[i][j]);
        BNew[i][j] = round(255 - BInit[i][j]);
      }
    }
    return color;
  }else{
    return NULL;
  }
}


/*
 * Calcul de l'histogramme d'une image de niveaux de gris
 * Entrée : image initiale (niveaux de gris)
 * Sortie : histogramme (matrice de int 1 x 256)
 */
Matrix Histogram(Image Im)
{
  if(ImType(Im) != GrayLevel || Im == NULL){
    return NULL;
  }

  //nb lignes et colonnes de l'image
  int nbLig = ImNbRow(Im);
  int nbCol = ImNbCol(Im);

  //alloue de la place pour l'histogramme
  //1 lignes et 256 colonnes
  Matrix histogram = MatCAlloc(Int,1,256); //cree une matrice d'1 ligne et 256 colonnes avec tous les élems init à 0

  //accesseur de la matrice
  int **mat = MatGetInt(histogram);
  //accesseur de l'image
  unsigned char **gray = ImGetI(Im);

  for(int i = 0; i < nbLig; i++){
    for(int j = 0; j < nbCol; j++){
      //on lit la valeur du niv de gris de l'image
      int nivGris = gray[i][j];
      //on augmente l'indice nivGris de la mat
      mat [0][nivGris] += 1;
    }
  }

  return histogram;
}


/*
 * Représentation d'un histogramme sous forme d'une image
 * Entrées : histogramme (matrice de int 1 x 256) et nombre de lignes de
 * l'image résultat (une échelle des niveaux de gris de 25 lignes est ajoutée
 * sous l'histogramme)
 * Sortie : image de niveaux de gris résultat
 */
Image Hist2Im(Matrix Hist, int NbLig)
{
	unsigned char **I;
	int *h,i,j,Max=0,NbCol=256,NbLig2=NbLig+25;
	Image Res;

	if (MatType(Hist)!=Int) return NULL;
  NbLig2=NbLig+25;
	Res=ImCAlloc(GrayLevel,NbLig2,NbCol);
  if (Res==NULL) return NULL;
	h=*MatGetInt(Hist);
	for (j=0;j<NbCol;j++)
		if (h[j]>Max) Max=h[j];
	I=ImGetI(Res);
	for (j=0;j<256;j++)
		for (i=NbLig-1;i>=(NbLig-NbLig*h[j]/Max);i--)
		    I[i][j]=255;
  for (j=0;j<256;j++)
    I[NbLig][j]=0;
  for (i=NbLig+1;i<NbLig2;i++)
    for (j=0;j<256;j++)
      I[i][j]=j;
	return Res;
}

/**
 * Fonction auxiliare de cout
 * Entrée: histogramme (matrice de int 1 x 256)
 * Entrée: niv de gris
 * Sortie: cout
*/
float Cout(Matrix Hist, int nivGris){
  if(Hist == NULL || MatType(Hist) != Int){
    fprintf(stderr, "Error: Invalid inputs\n");
    exit(EXIT_FAILURE);
  }

  int q1 = 0;
  int q2 = 0;
  int nbCol = MatNbCol(Hist);

  //accesseur matrice
  int ** mat = MatGetInt(Hist);
  //calcul de q1 et q2
  for(int k = 0; k < nbCol; k++){
    if(k < nivGris){
      q1 += mat [0][k];
    }else{
      q2 += mat[0][k];
    }
  }

  // éviter division par zéro
  if(q1 == 0 || q2 == 0){
     return FLT_MAX;
  }
  //calcul de mu1 et mu2
  float mu1 = 0.0;
  float mu2 = 0.0;
  for(int k = 0; k< nbCol; k++){
    if(k < nivGris){
      mu1 += k * mat [0][k];
    } else{
      mu2 += k * mat [0][k];
    }
  }

  mu1 = mu1 / q1;
  mu2 = mu2 / q2;

  float cout = 0.0;
  for(int k = 0; k< nbCol; k++){
    if(k < nivGris){
      cout += ((k - mu1)* (k - mu1)) * mat [0][k];
    } else{
      cout += ((k - mu2)* (k - mu2)) * mat [0][k];
    }
  }
  return cout;
}


/*
 * Calcul du seuil d'Otsu
 * Entrée : histogramme (matrice de int 1 x 256)
 * Sortie : seuil (niveau de gris) obtenu par la méthode d'Otsu
 */
unsigned char Otsu(Matrix Hist)
{
  if(Hist == NULL || MatType(Hist) != Int){
    fprintf(stderr, "Error: Invalid inputs\n");
    exit(EXIT_FAILURE);
  }

  int nbCol = MatNbCol(Hist);
  /*parcours de la matrice, on parcours juste les colonnes car matrice
  a une seule ligne, soit un vecteur
  */

  int s = 1;
  float min = Cout(Hist, 1);
  for(int i = 2; i < nbCol -1; i++){
    float c = Cout(Hist,i);
    if( c < min){
      min = c;
      s = i;
    }
  }
  return s;
}


/*
 * Calcul de l'histogramme cumulé à partir de l'histogramme
 * Entrée : histogramme (matrice de int 1 x 256)
 * Sortie : histogramme cumulé (matrice de int 1 x 256)
 */
Matrix Hist2CumHist(Matrix Hist)
{
  if(Hist == NULL || MatType(Hist) != Int || MatNbRow(Hist) != 1 || MatNbCol(Hist) != 256 ){
    return NULL;
  }
  int nbLig = MatNbRow(Hist);
  int nbCol = MatNbCol(Hist);

  //crée une nouvelle matrice pour l'hist cumulée
  Matrix HistCum = MatCAlloc(Int, nbLig, nbCol);

  //accesseurs de hist init et nouve hist
  int ** initMat = MatGetInt(Hist);
  int ** newMat = MatGetInt(HistCum);

  newMat[0][0] = initMat[0][0];
  for(int i = 1; i < nbCol; i++){
    //histc(i)= hist(i) + histc(i-1)
    newMat[0][i] = initMat[0][i] +  newMat[0][i-1];
  }

  return HistCum;
}

/**
 * Fonction qui trouve la valeur la plus proche d'un HistCum'(j)
 * à HistCum(i)
 * Entrée: Hist cumulée initial
 * Entrée: Hist cumulée désiré
 * Sortie: retourne une matrice de 2 ligne et 256 niv de gris de son équivalent
 */
/*Matrix closest(Matrix HistCumInit, Matrix HistCumDes){
  if(HistCumInit == NULL || HistCumDes == NULL){
    return NULL;
  }
  //on alloue de la place pour une martrice 1 * 256
  Matrix grayLevels = MatAlloc(Int,2,256);
  int ** matLevel = MatGetInt(grayLevels);
  //first row conatains tall the grey levels;
  for (int i = 0; i < 256; i++){
    matLevel [0][i] = i;
  }
  //second row
  

  //accesseurs hist
  int ** matInit = MatGetInt(HistCumInit);
  int ** matDes = MatGetInt(HistCumDes);
  

  //on cherche dans l'hist désirée la valeur la plus proche dans l'hist initial
  for(int i = 0; i < 256; i++){
    //calcule la difference entre les premiers valeurs de chaque hist
    int dist = abs(matDes [0][i] - matInit [0][i]);
    for(int j = 1; j < 256; j++){
      
    }  
  }


}*/


/*
 * Application d'une transformation ponctuelle à une image de niveaux de gris
 * Entreés : image initiale (niveaux de gris) et
 * transformation ponctuelle (matrice de int 1 x 256)
 * Sortie : image de niveaux de gris transformée
 */
Image AppLUT(Image Im, Matrix LUT)
{
  
  if(Im == NULL || ImType(Im) != GrayLevel || LUT == NULL || MatType(LUT) != Int){
    return NULL;
  }

  int nbLig = ImNbRow(Im);
  int nbCol = ImNbCol(Im);

  //alloue une nouvelle image
  Image newIm = ImAlloc(GrayLevel,nbLig,nbCol);

  //accesseurs images
  unsigned char ** imInit = ImGetI(Im);
  unsigned char ** imRes = ImGetI(newIm);
  int ** mat = MatGetInt(LUT);

  for(int i = 0; i < nbLig;i++){
    for(int j = 0; j < nbCol;j++){
      //imInit[i][j] ancien niveau de gri
      //mat[0][imInit[i][j]] nouveau niv de gris
      imRes[i][j] = mat[0][imInit[i][j]];
    }
  }
  
  return newIm;

  /*
  //on calcul l'histograme de notre image initial
  //Matrix histInit = Histogram(Im);

  //on calcul l'histrogramme cumulée à partir de l'hist de notre image initial
  //Matrix histInitCum = Hist2CumHist(histInit);

  //On calcul l'histogramme cumulée désirée à partir de l'hist LUT
  //Matrix histNewCum = Hist2CumHist(LUT);

  //pour chaque niveau de gris i, cherche le niv de gris j
   // dont la valeur de HistCum(j) est le plus proche de la valeur de HistCum(i)


  //accesseurs des matrices
  int ** matInit = MatGetInt(histInitCum);
  int ** matNew = MatGetInt(LUT);

  //accesseur image
  unsigned char ** gray = ImGetI(newIm);
  
  //parcours de l'image
  for(int i = 0; i < nbLig; i++){
    for(int j = 0; j < nbCol;j++){
      //mat[]
    }
  }


  for(int i = 0; i < 255;i++){
    //on affecte comme plus proche la premier valeur de matNew a matInit
    int closest = matNew [0][i];
    for(int j = 1; j < nbCol;j++){
      if(matNew [0][j] <= closest){
        closest = matNew[0][j];
      }
    }
  }*/
 


  
}


/*
 * Spécification d'histogramme
 * Entrées : histogramme cumulé de l'image et histogramme cumulé desiré
 * (on suppose que le dernier élément des deux histogrammes cumulés sont
 * les mêmes, c'est-à-dire qu'ils décrivent des images contenant le même nombre
 * de pixels)
 * Sortie : transformation ponctuelle (matrice 1 x 256)
 */
Matrix HistSpecif(Matrix CumHist, Matrix DesCumHist)
{
  if(CumHist == NULL || DesCumHist == NULL || MatType(CumHist) != Int || MatType(DesCumHist) != Int){
    return NULL;
  }

  //int nbLig = MatNbRow(CumHist);
  //int nbCol = MatNbCol(CumHist);

  //alloue une matrice 1 x 256
  Matrix transf = MatAlloc(Int,1,256);

  //accesseurs de mat

  int ** histInit = MatGetInt(CumHist);
  int ** histDes = MatGetInt(DesCumHist);
  int ** new = MatGetInt(transf);

  //on cherche dans l'hist désirée la valeur la plus proche dans l'hist initial
  //pour chaque niveau de gris i, cherche le niv de gris j
  // dont la valeur de HistCum(j) est le plus proche de la valeur de HistCum(i)

  for(int i = 0; i < 256; i++){
    int dist = abs(histInit[0][i] - histDes[0][0]);
    int niv;
    for(int j = 1; j < 256; j++){
      if(abs(histInit[0][i] - histDes[0][j]) < dist  ){
        dist = abs(histInit[0][i] - histDes[0][j]);
        niv = j;
      }
    }
    new[0][i] = niv;
  }
  return transf;
}


/*
 * Vérification de la validité d'une matrice représentant un élément
 * structurant binaire (pour l'érosion, la dilatation, etc.)
 * Entrée : matrice représentant un élément structurant
 * Sortie : 0 si la matrice est valide,
            SE_NOT_ODD si son nombre de lignes ou de colonnes n'est pas impair
            SE_NOT_INT si elle ne contient pas que des entiers
            SE_NOT_BIN si elle ne contient pas que des 0 et des 1
*/
int NotValidBinSE(Matrix StructuringElement)
{
  int **ES,NbLig,NbCol,i,j;

  if (MatType(StructuringElement)!=Int)
    return SE_NOT_INT;
  NbLig=MatNbRow(StructuringElement);
	if ((NbLig%2)!=1)
	  return SE_NOT_ODD;
  NbCol=MatNbCol(StructuringElement);
	if ((NbCol%2)!=1)
	  return SE_NOT_ODD;
  ES=MatGetInt(StructuringElement);
  for (i=0;i<NbLig;i++)
    for (j=0;j<NbCol;j++)
      if (ES[i][j]!=0 && ES[i][j]!=1)
        return SE_NOT_BIN;
  return 0;
}


/*
 * Vérification de la validité d'une matrice représentant un élément
 * structurant ternaire (pour la transformation "tout ou rien")
 * Entrée : matrice représentant un élément structurant
 * Sortie : 0 si la matrice est valide,
            SE_NOT_ODD si son nombre de lignes ou de colonnes n'est pas impair
            SE_NOT_INT si elle ne contient pas que des entiers
            SE_NOT_TERN si elle ne contient pas que des 0, des 1 et des 2
*/
int NotValidTernSE(Matrix StructuringElement)
{
  int **ES,NbLig,NbCol,i,j;

  if (MatType(StructuringElement)!=Int)
    return SE_NOT_INT;
  NbLig=MatNbRow(StructuringElement);
	if ((NbLig%2)!=1)
	  return SE_NOT_ODD;
  NbCol=MatNbCol(StructuringElement);
	if ((NbCol%2)!=1)
	  return SE_NOT_ODD;
  ES=MatGetInt(StructuringElement);
  for (i=0;i<NbLig;i++)
    for (j=0;j<NbCol;j++)
      if (ES[i][j]!=0 && ES[i][j]!=1 && ES[i][j]!=2)
        return SE_NOT_TERN;
  return 0;
}


/*
 * Amincissement d'une image binaire
 * Entreés : image binaire initiale et élément structurant (matrice de int
 * contenant uniquement des 0, des 1 et des 2 signifiant "peu importe")
 * Sortie : image binaire transformée
 */
Image Thinning(Image Im, Matrix StructuringElement)
{
  AFAIRE(NULL);
}

