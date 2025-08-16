#include <GL/glut.h>
#include <iostream>
#include <cmath>

// Global variables for user input
int xStart, yStart, xEnd, yEnd;

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0); // Set background color to black
    glColor3f(1.0, 1.0, 1.0);          // Set drawing color to white
    glPointSize(2.0);                  // Set point size to 2 pixels
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-500.0, 500.0, -500.0, 500.0);
}

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void bresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);



    int x = x1, y = y1;
    float dhal=dy/dx;
    if(dhal<=1){
            int p = 2 * dy - dx; // Initial decision parameter
    for (int i = 0; i <= dx; i++) {
        if (p<0) {
            drawPixel(x,y); // Swap x and y back for steep lines
            p+=2*dy;
            x+=1;

        } else {
            drawPixel(x, y);
             p+=2*dy-2*dx;
            x+=1;
            y+=1;
        }


    }}
    else{
       int p=2*dx-dy;
        if (p<0) {
            drawPixel(x,y); // Swap x and y back for steep lines
            p+=2*dx;
            y+=1;

        } else {
            drawPixel(x, y);
             p+=2*dx-2*dy;
            x+=1;
            y+=1;
        }

    }


    glFlush(); // Flush the OpenGL pipeline
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the line using user-provided coordinates
    bresenhamLine(xStart, yStart, xEnd, yEnd);
}

int main(int argc, char** argv) {
    // Get user input for line coordinates
    std::cout << "Enter the initial point: ";
    std::cin >> xStart >> yStart;
    std::cout << "Enter the ending point : ";
    std::cin >> xEnd >> yEnd;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham Line Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
