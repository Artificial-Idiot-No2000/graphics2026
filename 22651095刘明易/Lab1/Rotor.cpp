#include "scene.hpp"
void setup() { glfwSetWindowTitle(win, "Rotor / OpenGL"); }
void click(float, float) { paused = !paused; }
void key(int k) {
  if (k == 'F')
    mode = !mode;
  if (k == 'R')
    mode = 0;
}
void draw() {
  sky({.015, .048, .11}, {.12, .26, .34});
  camera({}, 8);
  glDisable(GL_LIGHTING);
  color(0x38768b);
  glBegin(GL_LINES);
  for (int i = -12; i <= 12; i++) {
    vertex({i * .5f, -1, -6});
    vertex({i * .5f, -1, 6});
    vertex({-6, -1, i * .5f});
    vertex({6, -1, i * .5f});
  }
  glEnd();
  glEnable(GL_LIGHTING);
  push({0, .12f * sin(t * 2), 0});
  rot(4 * sin(t), {0, 0, 1});
  int body = 0xe8eff5, black = 0x233142, orange = 0xff5821;
  box({}, {1.15, .45, 1.53}, body);
  box({0, .24, 0}, {.93, .14, 1.34}, black);
  box({0, .33, .27}, {.17, .06, .67}, orange);
  sphere({0, -.12, .75}, .34, black);
  tube({0, -.12, 1}, {0, -.12, 1.12}, .16, 0x2786aa);
  for (int s : {1, -1}) {
    tube({.46f * s, -.15, 0}, {.71f * s, -.65, 0}, .065, black);
    tube({.71f * s, -.65, -.56}, {.71f * s, -.65, .56}, .065, body);
    for (int j : {1, -1}) {
      V p(1.56 * s, 0, 1.33 * j);
      tube({}, p, .155, black, .1);
      tube(p - V(0, .18, 0), p + V(0, .23, 0), .2, j > 0 ? orange : body);
      push(p + V(0, .27, 0));
      rot(30 + j * s * (mode ? 0 : t * 730));
      box({}, {2.27, .045, .154}, black);
      for (float a : {-1.f, 1.f})
        box({a * 1.06f, 0, 0}, {.16, .05, .16}, orange);
      sphere({}, .113, body, 16);
      pop();
    }
  }
  pop();
  controls("01   /   QUADROTOR", "SPACE  Pause     F  Rotor lock     Drag  "
                                 "Orbit     Wheel  Zoom     R  Reset");
}
