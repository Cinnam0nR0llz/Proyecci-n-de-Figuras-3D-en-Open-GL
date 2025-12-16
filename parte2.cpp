#include <GL/glut.h>
#include <cmath>

// Tamaño ventana
int winWidth = 800, winHeight = 600;

// Modo de proyección actual
// 0 = perspectiva
// 1 = superior
// 2 = frontal
// 3 = lateral
// 4 = isometrica
int projectionMode = 0;

//OBJETOS DE LA ESCENA
void drawObjects() {
	// ---------- Esfera ----------
	glPushMatrix();
	glTranslatef(-4.0, 0.0, -10.0);
	//glColor3f(1.0, 0.3, 0.2);
	glColor3f(1.0, 0.0, 0.0);
	glutSolidSphere(3.0, 40, 40);
	glPopMatrix();
	
	// ---------- Cubo ----------
	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.0);
	//glColor3f(0.2, 0.6, 1.0);
	glColor3f(0.0, 1.0, 0.0);
	glutSolidCube(4.0);
	glPopMatrix();
	
	// ---------- Tetera ----------
	glPushMatrix();
	glTranslatef(6.0, -1.0, 10.0);
	//glColor3f(0.8, 0.2, 0.8);
	glColor3f(0.0, 0.0, 01.0);
	glutSolidTeapot(3.0);
	glPopMatrix();
}

//PROYECCIONES
void setProjection() {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	
	float aspect = (float)winWidth / (float)winHeight;
	
	switch (projectionMode) {
		
		// Perspectiva
	case 0:
		gluPerspective(110, aspect, 1, 200);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(10, 6, 10,   0, 0, 0,   0, 1, 0);
		break;
		
		// Superior (S)
	case 1:
		glOrtho(-20, 20, -20, 20, -50, 50);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(0, 15, 0,   0, 0, 0,   0, 0, 1);
		break;
		
		// Frontal (F)
	case 2:
		glOrtho(-10, 11, -10, 10, -30, 30);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(0, 0, 15,   0, 0, 0,   0, 1, 0);
		break;
		
		// Lateral (L)
	case 3:
		glOrtho(-25, 25, -25, 25, -100, 100);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(40, 0, 0,  0, 0, 0,   0, 1, 0);
		break;
		
		// Isométrica (I)
	case 4:
		glOrtho(-12, 12, -12, 12, -40, 40);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(12, 12, 12,   0, 0, 0,   0, 1, 0);
		break;
	}
}

//DISPLAY
void displayFcn() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	glEnable(GL_DEPTH_TEST);
	
	setProjection();
	
	drawObjects();
	
	glFlush();
}

//RESHAPE
void reshapeFcn(int w, int h) {
	winWidth = w;
	winHeight = h;
	glViewport(0, 0, w, h);
}

void keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'P': case 'p': projectionMode = 0; break;
	case 'S': case 's': projectionMode = 1; break;
	case 'F': case 'f': projectionMode = 2; break;
	case 'L': case 'l': projectionMode = 3; break;
	case 'I': case 'i': projectionMode = 4; break;
	}
	glutPostRedisplay();
}

int main(int argc, char **argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(winWidth, winHeight);
	glutCreateWindow("Practica 7 - parte 2");
	
	glClearColor(1,1,1,1);
	
	glutDisplayFunc(displayFcn);
	glutReshapeFunc(reshapeFcn);
	glutKeyboardFunc(keyboard);
	
	glutMainLoop();
	return 0;
}
