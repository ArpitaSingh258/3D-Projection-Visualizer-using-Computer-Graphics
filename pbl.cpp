#include <graphics.h>
#include <iostream>
#include <math.h>
using namespace std;

// 3D Point Structure
struct Point3D {
    float x, y, z;
};

float angleX = 0, angleY = 0;  // rotation angles

// Rotate points around X and Y axes
Point3D rotatePoint(Point3D p) {
    Point3D r = p;
    float radX = angleX * 3.1416 / 180;
    float radY = angleY * 3.1416 / 180;

    // Rotate around Y
    float tempX = r.x * cos(radY) + r.z * sin(radY);
    float tempZ = -r.x * sin(radY) + r.z * cos(radY);
    r.x = tempX;
    r.z = tempZ;

    // Rotate around X
    float tempY = r.y * cos(radX) - r.z * sin(radX);
    r.z = r.y * sin(radX) + r.z * cos(radX);
    r.y = tempY;

    return r;
}

// Orthographic projection
void projectOrthographic(Point3D p, int &x, int &y) {
    x = 320 + p.x;
    y = 240 - p.y;
}

// Perspective projection
void projectPerspective(Point3D p, int &x, int &y) {
    float d = 200;
    x = 320 + (p.x * d) / (p.z + d);
    y = 240 - (p.y * d) / (p.z + d);
}

// Draw cube or cuboid
void drawBox(Point3D shape[], void (*proj)(Point3D, int&, int&)) {
    int x[8], y[8];
    for (int i = 0; i < 8; i++) {
        Point3D rotated = rotatePoint(shape[i]);
        proj(rotated, x[i], y[i]);
    }

    // Draw edges
    line(x[0], y[0], x[1], y[1]);
    line(x[1], y[1], x[2], y[2]);
    line(x[2], y[2], x[3], y[3]);
    line(x[3], y[3], x[0], y[0]);
    line(x[4], y[4], x[5], y[5]);
    line(x[5], y[5], x[6], y[6]);
    line(x[6], y[6], x[7], y[7]);
    line(x[7], y[7], x[4], y[4]);
    for (int i = 0; i < 4; i++)
        line(x[i], y[i], x[i + 4], y[i + 4]);
}

// Draw pyramid
void drawPyramid(Point3D shape[], void (*proj)(Point3D, int&, int&)) {
    int x[5], y[5];
    for (int i = 0; i < 5; i++) {
        Point3D rotated = rotatePoint(shape[i]);
        proj(rotated, x[i], y[i]);
    }

    // Base square
    line(x[0], y[0], x[1], y[1]);
    line(x[1], y[1], x[2], y[2]);
    line(x[2], y[2], x[3], y[3]);
    line(x[3], y[3], x[0], y[0]);

    // Sides to apex
    for (int i = 0; i < 4; i++)
        line(x[i], y[i], x[4], y[4]);
}

// Draw sphere (simple wireframe)
void drawSphere(void (*proj)(Point3D, int&, int&)) {
    for (int theta = 0; theta < 360; theta += 15) {
        for (int phi = -90; phi < 90; phi += 15) {
            float r = 60;
            Point3D p;
            p.x = r * cos(phi * 3.14 / 180) * cos(theta * 3.14 / 180);
            p.y = r * sin(phi * 3.14 / 180);
            p.z = r * cos(phi * 3.14 / 180) * sin(theta * 3.14 / 180);
            Point3D rotated = rotatePoint(p);
            int x, y;
            proj(rotated, x, y);
            putpixel(x, y, WHITE);
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    cout << "Choose Shape:\n1. Cube\n2. Cuboid\n3. Pyramid\n4. Sphere\nEnter choice: ";
    int choice;
    cin >> choice;

    void (*projection)(Point3D, int&, int&) = projectPerspective;

    // Define shapes
    Point3D cube[8] = {
        {-50, -50, -50}, {50, -50, -50}, {50, 50, -50}, {-50, 50, -50},
        {-50, -50, 50}, {50, -50, 50}, {50, 50, 50}, {-50, 50, 50}
    };

    Point3D cuboid[8] = {
        {-70, -40, -30}, {70, -40, -30}, {70, 40, -30}, {-70, 40, -30},
        {-70, -40, 30}, {70, -40, 30}, {70, 40, 30}, {-70, 40, 30}
    };

    Point3D pyramid[5] = {
        {-50, -50, 50}, {50, -50, 50}, {50, -50, -50}, {-50, -50, -50}, {0, 50, 0}
    };

    outtextxy(10, 10, (char*)"3D Projection Visualizer");
    outtextxy(10, 30, (char*)"Arrow keys: Rotate | O: Orthographic | P: Perspective | ESC: Exit");

    while (true) {
        cleardevice();

        if (choice == 1)
            drawBox(cube, projection);
        else if (choice == 2)
            drawBox(cuboid, projection);
        else if (choice == 3)
            drawPyramid(pyramid, projection);
        else if (choice == 4)
            drawSphere(projection);

        if (kbhit()) {
            char ch = getch();
            if (ch == 27) break;
            if (ch == 'o' || ch == 'O') projection = projectOrthographic;
            if (ch == 'p' || ch == 'P') projection = projectPerspective;
            if (ch == 72) angleX -= 5;
            if (ch == 80) angleX += 5;
            if (ch == 75) angleY -= 5;
            if (ch == 77) angleY += 5;
        }

        delay(40);
    }

    closegraph();
    return 0;
}
