#include "scene.hpp"
void key(int) {}
void click(float, float) {}
void setup() { glfwSetWindowTitle(win, "Hello World"); }
void draw() {
  hud();
  float w = 320.f * H / W * 1280 / 720;
  if (paused)
    text(463, 320, "Hello World", 58);
  else
    rect(640 - w / 2, 200, w, 320, 0xffffff);
}
