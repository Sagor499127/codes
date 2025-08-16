#include <GL/glut.h>
#include <iostream>

int xc, yc, r;

void plotPoints(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
    glEnd();
}

void MPC() {
    int x = 0, y = r;
    int d = 1 - r;

    plotPoints(x, y);

    while (x<=y) {

        if (d < 0) {
            d +=2*x+3;
            x+=1;
        } else {
            d +=2*x-2*y+5;
            x+=1;
            y-=1;
        }
        plotPoints(x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 0.0);  // Circle color
    bresenhamCircle();
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);  // Background color
    glColor3f(0.0, 0.0, 0.0);          // Point color
    gluOrtho2D(-500, 500, -500, 500);  // Set the coordinate system
}

int main(int argc, char** argv) {
    std::cout << "Enter the center value: ";
    std::cin >> xc >> yc;
    std::cout << "Enter the radius: ";
    std::cin >> r;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham Circle Drawing");
    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}

