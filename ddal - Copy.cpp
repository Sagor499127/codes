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
    gluOrtho2D(0.0, 500.0, 0.0, 500.0);
}

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y); // Ensure x and y are integers
    glEnd();
}

void DDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    float x = x1;
    float y = y1;
    float dhal=dy/dx;
    if(dhal<=1)
    {  while(x<x2)
    {drawPixel(static_cast<int>(round(x)), static_cast<int>(round(y)));
        x+=1;
        y+=dhal;
    }
    }
    else{
            while(y<y2) {
         drawPixel(static_cast<int>(round(x)), static_cast<int>(round(y)));
         x+=1/dhal;
         y+=1;
            }

    }
    glFlush(); // Flush the OpenGL pipeline
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the line using user-provided coordinates
    DDA(xStart, yStart, xEnd, yEnd);
}

int main(int argc, char** argv) {
    // Get user input for line coordinates
    std::cout << "Enter the starting point of the line (x1 y1): ";
    std::cin >> xStart >> yStart;
    std::cout << "Enter the ending point of the line (x2 y2): ";
    std::cin >> xEnd >> yEnd;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA Line Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
