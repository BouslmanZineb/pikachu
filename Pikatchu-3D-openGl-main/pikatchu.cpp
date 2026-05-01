/* inclusion des fichiers d'en-tete freeglut */
#include <cstdio>
#include <cstdlib>
#include <GL/glut.h>
#include <cmath>
#include <GL/freeglut.h>
#include <jpeglib.h>
#include <jerror.h>

#ifdef __WIN32
#pragma comment (lib, "jpeg.lib")
#endif

char presse;
int anglex,angley,x,y,xold,yold;

/* Prototype des fonctions */
void affichage();
void clavier(unsigned char touche,int x,int y);
void fleches(int touche,int x,int y);
void reshape(int x,int y);
void mouse(int bouton,int etat,int x,int y);
void mousemotion(int x,int y);

void affichageCorps();
void affichageBalle();
void affichageSol();
void initSphere(int nm, int np, double r, int texture);
void initCube();
void animOreille();
void animballe();
void DeclencheANimation();
void initLumiereFixe();
void initLumiereMouv();

//chargement de textures
void loadJpegImage(char *fichier, unsigned char **texture, int *l, int *h);
unsigned char *texture1=NULL;
unsigned char *texture2=NULL;
int ltex1, htex1, ltex2, htex2;
GLuint texObject[2];

//angle pour la lumière
double angle=1.0;

//zoom de la perspective à l'aide des touches 'z','Z'
double zoom=1.0;

//déplacement de la caméra à l'aide des flèches
double eyex=0.0, eyey=0.0;

//rotation
int R=0;

int g=1;
float xb = 1.2f, zb = 0.0f;
int etape = 0;   // 0=droite  1=bas 2=gauche 3=haut
bool animBalleOn = false;  // au début la balle est arrêtée
bool balleVisible = true;
float hauteurPika = 0.0f;      // position Y actuelle
float hauteurMax = 1.2f;       // hauteur maximale du saut
float vitesseSaut = 0.06f;     // vitesse de saut
bool enSaut = false;
bool monter = true;            // direction monte ou descend


/*class Point*/
class Point{
    public :
    //coordonnées x, y et z du point
    double x;
    double y;
    double z;
    // couleur r, v et b du point
    float r;
    float g;
    float b;
};


int main(int argc,char **argv){

  /* initialisation de glut et creation
     de la fenetre */
  glutInit(&argc,argv);
  glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
  glutInitWindowPosition(200,200);
  glutInitWindowSize(700,600);
  glutCreateWindow("pikachu");

  /* Initialisation d'OpenGL */
  glClearColor(0.0,0.0,0.0,0.0);
  glPointSize(2.0);
  glColor3f(1.0,1.0,1.0);
  glEnable(GL_DEPTH_TEST);

  /*chargement des textures*/
  loadJpegImage("./ball.jpeg", &texture2, &ltex2, &htex2);
  loadJpegImage("./dol3.jpg", &texture1, &ltex1, &htex1);

  /* enregistrement des fonctions de rappel */
  glutDisplayFunc(affichage);
  glutKeyboardFunc(clavier);
  glutSpecialFunc(fleches);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMotionFunc(mousemotion);
  glutIdleFunc(DeclencheANimation);
  glutMainLoop();

  //on libère l'espace alloué par les textures
  free(texture1);
  free(texture2);

  return 0;
}


void affichage()
{
  /* effacement de l'image avec la couleur de fond */
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glShadeModel(GL_SMOOTH);


  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-5*zoom,5*zoom,-5*zoom,5*zoom,-5,5);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  //position de la caméra
  gluLookAt(eyex,eyey,2.0,0.0,0.0,0.0,0.0,1.0,0.0);

  //activation des deux types de lumières
 glEnable(GL_LIGHTING);
initLumiereFixe();
initLumiereMouv();

glEnable(GL_COLOR_MATERIAL);
glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

// Reflet speculaire
GLfloat mat_spec[] = {0.4f, 0.4f, 0.4f, 1.0f};
GLfloat mat_shin[] = {40.0f};

glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_spec);
glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shin);

glEnable(GL_NORMALIZE);


  glRotatef(angley,1.0,0.0,0.0);
  glRotatef(anglex,0.0,1.0,0.0);

glPushMatrix();
    glTranslatef(0.0f, hauteurPika, 0.0f);  //  Saut en Y
    affichageCorps();
glPopMatrix();

// TEXURE BALLE
if (balleVisible) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texObject[1]);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ltex2, htex2, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, texture2);

    affichageBalle();

    glDisable(GL_TEXTURE_2D);
}

//TEXTURE SOL
glEnable(GL_TEXTURE_2D);
glBindTexture(GL_TEXTURE_2D, texObject[0]);

glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ltex1, htex1, 0,
             GL_RGB, GL_UNSIGNED_BYTE, texture1);

glColor3f(1.0f, 1.0f, 1.0f);
affichageSol();


glDisable(GL_TEXTURE_2D);

  //animation automatique
  //glutIdleFunc(animOreille);
   /* glutIdleFunc(DeclencheANimation);
    glutMainLoop();*/



  glFlush();

  //On echange les buffers
  glutSwapBuffers();



}

void clavier(unsigned char touche,int x,int y)
{
  switch (touche)
    {
    case 'p': /* affichage du carre plein */
      glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
      glutPostRedisplay();
      break;
    case 'f': /* affichage en mode fil de fer */
      glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
      glutPostRedisplay();
      break;
    case 's' : /* Affichage en mode sommets seuls */
      glPolygonMode(GL_FRONT_AND_BACK,GL_POINT);
      glutPostRedisplay();
      break;
    case 'd':
      glEnable(GL_DEPTH_TEST);
      glutPostRedisplay();
      break;
    case 'D':
      glDisable(GL_DEPTH_TEST);
      glutPostRedisplay();
      break;
    case 'z':   /*faire un zoom avant*/
        zoom *=0.9;
        glutPostRedisplay();
        break;
    case 'Z':   /* faire un zoom arrière*/
        zoom *=1.1;
        glutPostRedisplay();
        break;
   case 'b':   // start animation balle
    animBalleOn = true;
    break;

    case 'B':   // arrêter mouvement balle
       animBalleOn = false;
    break;
case 'h'://cacher la balle
    balleVisible = false;
    glutPostRedisplay();
    break;

case 'H'://rendre la balle visible
    balleVisible = true;
    glutPostRedisplay();
    break;
case 'j':    // faire sauter Pikachu
    if(!enSaut){
        enSaut = true;
        monter = true;   // commence en montant
    }
    break;


    case 'q' : /*la touche 'q' permet de quitter le programme */
      exit(0);
    }
}

void fleches(int touche,int x, int y){
    switch(touche){
        case GLUT_KEY_UP :
            eyey +=0.5;
            glutPostRedisplay();
            break;
        case GLUT_KEY_DOWN :
            eyey -=0.5;
            glutPostRedisplay();
            break;
        case GLUT_KEY_LEFT :
            eyex -=0.5;
            glutPostRedisplay();
            break;
        case GLUT_KEY_RIGHT :
            eyex +=0.5;
            glutPostRedisplay();
            break;
    }
}

void reshape(int x,int y)
{
  if (x<y)
    glViewport(0,(y-x)/2,x,x);
  else
    glViewport((x-y)/2,0,y,y);
}

void mouse(int button, int state,int x,int y)
{
  /* si on appuie sur le bouton gauche */
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
  {
    presse = 1; /* le booleen presse passe a 1 (vrai) */
    xold = x; /* on sauvegarde la position de la souris */
    yold=y;
  }
  /* si on relache le bouton gauche */
  if (button == GLUT_LEFT_BUTTON && state == GLUT_UP)
    presse=0; /* le booleen presse passe a 0 (faux) */
}

void mousemotion(int x,int y)
  {
    if (presse) /* si le bouton gauche est presse */
    {
      /* on modifie les angles de rotation de l'objet
     en fonction de la position actuelle de la souris et de la derniere
     position sauvegardee */
      anglex=anglex+(x-xold);
      angley=angley+(y-yold);
      glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */
    }

    xold=x; /* sauvegarde des valeurs courante de le position de la souris */
    yold=y;
  }

void animOreille(){
    if(g && R<=-10){
        g=0;
    }else if(g){
        R-=1;
    }
    if(!g && R>=40){
        g=1;
    }else if(!g){
        R+=1;
    }
    glutPostRedisplay();
}
void animballe() {

    float vitesse = 0.15f;


    // ÉTAPE 0 : aller vers +X
    if(etape == 0) {
        xb += vitesse;
        if (xb >= 2.5f) etape = 1;
    }

    // ÉTAPE 1 : aller vers +Z
    else if(etape == 1) {
        zb += vitesse;
        if (zb >= 2.5f) etape = 2;
    }

    // ÉTAPE 2 : aller vers -X

    else if(etape == 2) {
        xb -= vitesse;
        if (xb <= -2.5f) etape = 3;
    }

    // ÉTAPE 3 : aller vers -Z

    else if(etape == 3) {
        zb -= vitesse;
        if (zb <= -2.5f) etape = 0;   // on recommence
    }

    glutPostRedisplay();
}
void DeclencheANimation(){
        // faire tourner la lumière
    angle += 0.01;                 // vitesse rotation
    if(angle > 2*M_PI) angle -= 2*M_PI;

   // animOreille();              // TOUJOURS automatique

    if(animBalleOn){
        animballe();          // seulement si activée par clavier
    }

// Animation du saut de Pikachu
if(enSaut){
    if(monter){
        hauteurPika += vitesseSaut;
        if(hauteurPika >= hauteurMax){
            monter = false;    // commence à redescendre
        }
    } else {
        hauteurPika -= vitesseSaut;
        if(hauteurPika <= 0.0f){
            hauteurPika = 0.0f;
            enSaut = false;    // fin du saut
        }
    }
}


    glutPostRedisplay();
}


//méthodes qui dessine le pikachu

// Dessine une simple balle

void affichageBalle(){
    if(balleVisible) {
    glPushMatrix();
        glTranslatef(xb, 0.3f, zb);
         glRotatef(180,0,1,0);

        glColor3f(1.0f, 1.0f, 1.0f);

        initSphere(30, 20, 0.5, 1);   // afficher avec texture enroulée

    glPopMatrix();
    }
}

void affichageSol() {
    glPushMatrix();
        glTranslatef(-0.0f, -0.25f, 0.0f);
        glScalef(8.0,0.2,8.0);
        initCube();
    glPopMatrix();
}


void affichageCorps(){

   //Corps
    glPushMatrix();
        glColor3f(1.0,0.9,0.0);
        glTranslatef(-0.8,1.0,0.0);
        glRotatef(-90,0,0,1);

        initSphere(30, 20, 1.1, 0);

    glPopMatrix();
    glPushMatrix();
        glColor3f(1.0,0.9,0.0);
        glTranslatef(-0.8,2.0,0.0);
        glRotatef(-90,0,0,1);
        //tête : sphère
        initSphere(20, 15, 1.0, 0);


    glPopMatrix();

    glPushMatrix();
        glColor3f(1.0,0.9,0.0);
        glTranslatef(-0.8,3.0,0.0);
        glRotatef(180,0,1,0);
        initSphere(20, 15, 1.0, 0);


    glPopMatrix();



        // Oreille droite
        glPushMatrix();
            glTranslatef(-0.8,4.0,0.5);
            glRotatef(-10.0f+R, 1.0f, 0.0f, 0.0f);
            glColor3f(1.0,0.9,0.0);
            glScalef(0.25f, 0.9f, 0.25f);
            initSphere(20, 20, 0.6, 0);
            glTranslatef(0.0f, 0.6f, 0.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            glScalef(1.0f, 0.5f, 1.0f);
            initSphere(16, 16, 0.4, 0);
        glPopMatrix();

        // Oreille gauche
        glPushMatrix();
            glTranslatef(-0.6,4.0,-0.5);
            glRotatef(10.0f-R, 1.0f, 0.0f, 0.0f);
           glColor3f(1.0,0.9,0.0);
            glScalef(0.25f, 0.9f, 0.25f);
            initSphere(20, 20, 0.6, 0);
            glTranslatef(0.0f, 0.6f, 0.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            glScalef(1.0f, 0.5f, 1.0f);
            initSphere(16, 16, 0.4, 0);
        glPopMatrix();


        // OEIL DROIT
        glPushMatrix();
            glTranslatef(-0.05f, 3.25f, 0.5f);
            glColor3f(0.0f, 0.0f, 0.0f);
            glScalef(0.27f, 0.31f, 0.27f);
            initSphere(16, 16, 0.5, 0);
            glTranslatef(0.5f, 0.0f, 0.0f);
            glColor3f(1.0f, 1.0f, 1.0f);
            glScalef(0.35f, 0.35f, 0.35f);
            initSphere(20, 20, 0.5, 0);
        glPopMatrix();

        // OEIL GAUCHE
        glPushMatrix();
            glTranslatef(-0.05f, 3.25f, -0.5f);
            glColor3f(0.0f, 0.0f, 0.0f);
           glScalef(0.27f, 0.31f, 0.27f);
            initSphere(16, 16, 0.5, 0);
            glTranslatef(0.5f, 0.0f, 0.0f);
            glColor3f(1.0f, 1.0f, 1.0f);
            glScalef(0.35f, 0.35f, 0.35f);
            initSphere(20, 20, 0.5, 0);
        glPopMatrix();



    // bras droit
    glPushMatrix();
        glTranslatef(-0.8,1.8,1.2);
        glRotatef(-30.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(1.0,0.9,0.0);
        glScalef(0.35f, 1.0f, 0.35f);
        initSphere(20, 20, 0.65, 0);
    glPopMatrix();

    // bras gauche
    glPushMatrix();
        glTranslatef(-0.8,1.8,-1.2);
        glRotatef(30.0f, 1.0f, 0.0f, 0.0f);
       glColor3f(1.0,0.9,0.0);
        glScalef(0.35f, 1.0f, 0.35f);
         initSphere(20, 20, 0.65, 0);
    glPopMatrix();


//   QUEUE DE PIKACHU



    glPushMatrix();
        glColor3f(0.25f, 0.1f, 0.0f);      // marron foncé
        glTranslatef(-1.9f, 1.4f, 0.0f);
        glRotatef(-45, 0, 0, 1);
        glScalef(0.7f, 0.4f, 0.15f);
        initCube();
    glPopMatrix();

    // Segment 2
    glPushMatrix();
        glColor3f(1.0, 0.9, 0.0);
        glTranslatef(-2.35f, 1.7f, 0.0f);
        glRotatef(-45, 0, 0, 0);
       // glRotatef(45, 20.5, -20,-1);
        glScalef(0.9f, 0.5f, 0.3);
        initCube();
    glPopMatrix();

    // Segment 3 : angle zigzag
    glPushMatrix();
        glColor3f(1.0, 0.9, 0.0);
        glTranslatef(-2.7f, 2.0f, 0.0f);
        glRotatef(-90, 0, 0, 1);
        glScalef(1.0f, 0.4f, 0.15f);
        initCube();
    glPopMatrix();

    //Segment 4
    glPushMatrix();
        glColor3f(1.0, 0.9, 0.0);
        glTranslatef(-3.3f, 2.75, 0.0f);
        glRotatef(-30, 0, 0, 1);
        glScalef(1.6f, 0.50f, 0.35f);
        initCube();
    glPopMatrix();




// jambe droite
glPushMatrix();
    glTranslatef(-0.35f, 0.1f, 0.5f);
    glRotatef(90,0,0,1);
    glScalef(0.45f, 1.0f, 0.55f);

     initSphere(20, 20, 0.8, 0);

glPopMatrix();

// jambe gauche
glPushMatrix();
    glTranslatef(-0.35f, 0.1f, -0.5f);
    glRotatef(90,0,0,1);
    glScalef(0.45f, 1.0f, 0.55f);
    initSphere(20, 20, 0.8, 0);
glPopMatrix();


// joue droite
glPushMatrix();
    glTranslatef(-0.25f, 2.85f, 0.55f);
    glColor3f(1.0f, 0.0f, 0.0f);
    glScalef(0.55f, 0.45f, 0.55f);
    initSphere(20, 20, 0.55, 0);
glPopMatrix();

// joue gauche
glPushMatrix();
    glTranslatef(-0.25f, 2.85f, -0.55f);
    glColor3f(1.0f, 0.0f, 0.0f);
    glScalef(0.55f, 0.45f, 0.55f);
    initSphere(20, 20, 0.55, 0);
glPopMatrix();

// NEZ
glPushMatrix();
    glTranslatef(0.21f, 2.95f, 0.05f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(8.0f);

    glBegin(GL_POINTS);
        glVertex3f(0.0f, 0.0f, 0.0f);
    glEnd();
glPopMatrix();


//BOUCHE
glPushMatrix();
    glTranslatef(0.19f, 2.70f, 0.05f);
    glRotatef(-90, 0, 1, 0);
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);

    glBegin(GL_LINES);
        // ligne gauche
        glVertex3f(0.0f,  0.0f, 0.0f);
        glVertex3f(0.10f, -0.12f, 0.0f);

        // ligne droite
        glVertex3f(0.0f,  0.0f, 0.0f);
        glVertex3f(-0.10f, -0.12f, 0.0f);
    glEnd();
glPopMatrix();



}


// méthode qui initialise les sphères

void initSphere(int nm, int np, double r, int texture){

    //Tableau pour stocker les indices des sommets par face pour la sphere
    int fSphere[(np-1)*nm][4];
    for(int j=0; j<np-1; j++){
        for(int i=0; i<nm; i++){
            fSphere[i+j*nm][0]=i+j*nm;
            fSphere[i+j*nm][1]=(i+1)%nm+j*nm;
            fSphere[i+j*nm][2]=(i+1)%nm+(j+1)*nm;
            fSphere[i+j*nm][3]=i+(j+1)*nm;
        }
    }
    //Tableau pour stocker les sommets de la sphere
    Point pSphere[nm*np];
    for(int j=0; j<np; j++){
        for(int i=0; i<nm; i++){
            pSphere[i+j*nm].x = r*cos(i*(2*M_PI)/nm)*cos(-M_PI/2+j*M_PI/(np-1));
            pSphere[i+j*nm].z = r*sin(i*(2*M_PI)/nm)*cos(-M_PI/2+j*M_PI/(np-1));
            pSphere[i+j*nm].y = r*sin(-M_PI/2+j*M_PI/(np-1));
        }
    }
    //affichage des côtés
    if(!texture){
        for(int j=0; j<(np-1); j++){
            for (int i=0; i<nm; i++){
                glBegin(GL_POLYGON);
                    glVertex3f(pSphere[fSphere[i+j*nm][0]].x,pSphere[fSphere[i+j*nm][0]].y,pSphere[fSphere[i+j*nm][0]].z);
                    glVertex3f(pSphere[fSphere[i+j*nm][1]].x,pSphere[fSphere[i+j*nm][1]].y,pSphere[fSphere[i+j*nm][1]].z);
                    glVertex3f(pSphere[fSphere[i+j*nm][2]].x,pSphere[fSphere[i+j*nm][2]].y,pSphere[fSphere[i+j*nm][2]].z);
                    glVertex3f(pSphere[fSphere[i+j*nm][3]].x,pSphere[fSphere[i+j*nm][3]].y,pSphere[fSphere[i+j*nm][3]].z);
                glEnd();
            }
        }
    }

    //affichage des textures enroulées
    if(texture==1){
        for(int j=0; j<np-1; j++){
            for(int i=0; i<nm; i++){
                glBegin(GL_POLYGON);

                glTexCoord2f((double)i/(double)nm,(double)j/(double)(np-1));
                glVertex3f(pSphere[fSphere[i+j*nm][0]].x,pSphere[fSphere[i+j*nm][0]].y,pSphere[fSphere[i+j*nm][0]].z);

                glTexCoord2f((double)(i+1)/(double)nm,j/(double)(np-1));
                glVertex3f(pSphere[fSphere[i+j*nm][1]].x,pSphere[fSphere[i+j*nm][1]].y,pSphere[fSphere[i+j*nm][1]].z);

                glTexCoord2f((double)(i+1)/(double)nm,(double)(j+1)/(double)(np-1));
                glVertex3f(pSphere[fSphere[i+j*nm][2]].x,pSphere[fSphere[i+j*nm][2]].y,pSphere[fSphere[i+j*nm][2]].z);

                glTexCoord2f((double)i/(double)nm,(double)(j+1)/(double)(np-1));
                glVertex3f(pSphere[fSphere[i+j*nm][3]].x,pSphere[fSphere[i+j*nm][3]].y,pSphere[fSphere[i+j*nm][3]].z);

                glEnd();
            }
        }
    }

    //affichage de texture par face
    glutPostRedisplay();
}

void initCube()
{

    glBegin(GL_POLYGON);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f,  0.5f, -0.5f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.5f,  0.5f, -0.5f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.5f,  0.5f,  0.5f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f,  0.5f,  0.5f);
    glEnd();


    //Face du bas
    glBegin(GL_POLYGON);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f( 0.5f, -0.5f, -0.5f);
        glVertex3f( 0.5f, -0.5f,  0.5f);
        glVertex3f(-0.5f, -0.5f,  0.5f);
    glEnd();

    //Face avant
    glBegin(GL_POLYGON);
        glVertex3f(-0.5f, -0.5f,  0.5f);
        glVertex3f( 0.5f, -0.5f,  0.5f);
        glVertex3f( 0.5f,  0.5f,  0.5f);
        glVertex3f(-0.5f,  0.5f,  0.5f);
    glEnd();

    //Face arrière
    glBegin(GL_POLYGON);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f( 0.5f, -0.5f, -0.5f);
        glVertex3f( 0.5f,  0.5f, -0.5f);
        glVertex3f(-0.5f,  0.5f, -0.5f);
    glEnd();

    // Face droite
    glBegin(GL_POLYGON);
        glVertex3f( 0.5f, -0.5f, -0.5f);
        glVertex3f( 0.5f, -0.5f,  0.5f);
        glVertex3f( 0.5f,  0.5f,  0.5f);
        glVertex3f( 0.5f,  0.5f, -0.5f);
    glEnd();

    //Face gauche
    glBegin(GL_POLYGON);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f(-0.5f, -0.5f,  0.5f);
        glVertex3f(-0.5f,  0.5f,  0.5f);
        glVertex3f(-0.5f,  0.5f, -0.5f);
    glEnd();
}


//     Lumière fixe, lumière mouvante

void initLumiereFixe()
{
    glEnable(GL_LIGHT0);

    // ambiante
    GLfloat globalAmb[] = {0.10f, 0.10f, 0.10f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    // Light0 = lumière principale douce
    GLfloat amb0[]  = {0.18f, 0.18f, 0.18f, 1.0f};
    GLfloat dif0[]  = {0.55f, 0.55f, 0.55f, 1.0f};
    GLfloat spec0[] = {0.40f, 0.40f, 0.40f, 1.0f};

    GLfloat pos0[]  = {3.0f, 4.0f, 3.5f, 1.0f};

    glPushMatrix();
        glLoadIdentity();
        glLightfv(GL_LIGHT0, GL_POSITION, pos0);
    glPopMatrix();

    glLightfv(GL_LIGHT0, GL_AMBIENT,  amb0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  dif0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec0);

    // Atténuation douce
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION,   0.08f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION,0.008f);
}

void initLumiereMouv()
{
    glEnable(GL_LIGHT1);


    GLfloat amb1[]  = {.05f, 0.05f, 0.05f, 1.0f};
    GLfloat dif1[]  = {0.55f, 0.52f, 0.45f, 1.0f};
    GLfloat spec1[] = {0.20f, 0.20f, 0.20f, 1.0f};

    float r = 3.5f;
    GLfloat pos1[] = {
        (float)(r * cos(angle)),
        2.2f,
        (float)(r * sin(angle)),
        1.0f
    };

    glPushMatrix();
        glLoadIdentity();
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);
    glPopMatrix();

    glLightfv(GL_LIGHT1, GL_AMBIENT,  amb1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  dif1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, spec1);

    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION,   0.06f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION,0.015f);
}



//méthode qui charge une texture


void loadJpegImage(char *fichier, unsigned char **texture, int *l, int *h)
{
  struct jpeg_decompress_struct cinfo;
  struct jpeg_error_mgr jerr;
  FILE *file;
  unsigned char *ligne;

  cinfo.err = jpeg_std_error(&jerr);
  jpeg_create_decompress(&cinfo);
#ifdef __WIN32
  if (fopen_s(&file,fichier,"rb") != 0)
    {
      fprintf(stderr,"Erreur : impossible d'ouvrir le fichier texture.jpg\n");
      exit(1);
    }
#elif __GNUC__
  if ((file = fopen(fichier,"rb")) == 0)
    {
      fprintf(stderr,"Erreur : impossible d'ouvrir le fichier texture.jpg\n");
      exit(1);
    }
#endif
  jpeg_stdio_src(&cinfo, file);
  jpeg_read_header(&cinfo, TRUE);

  if (cinfo.jpeg_color_space==JCS_GRAYSCALE) {
    fprintf(stdout,"Erreur : l'image doit etre de type RGB\n");
    exit(1);
  }

  jpeg_start_decompress(&cinfo);

  *l=cinfo.image_width;
  *h=cinfo.image_height;

  *texture=(unsigned char *)malloc((*l)*(*h)*3);

  ligne=*texture;
  while (cinfo.output_scanline<cinfo.output_height){
      ligne=*texture+3*(*l)*((*h)-cinfo.output_scanline-1);
      jpeg_read_scanlines(&cinfo,&ligne,1);
    }

  jpeg_finish_decompress(&cinfo);
  jpeg_destroy_decompress(&cinfo);

  //on libère la mémoire temporaire
  //free(ligne);
  //on vérifie que la texture aie bien été chargée
  printf("Image chargee avec succes : %dx%d pixels.\n", *l, *h);

}




