#include "scene.hpp"
GLuint night, prog, maps[3];
int picked = -1;
V pos[3];
float radius[] = {1.5, .76, .27};
string names[] = {"SUN", "EARTH", "MOON"};
glm::mat4 vp;
void setup() {
  glfwSetWindowTitle(win, "Orbit / Solar system");
  for (int i = 0; i < 3; i++)
    maps[i] = texture(i == 0 ? "sun" : i == 1 ? "earth" : "moon");
  night = texture("night");
  yaw = -.72;
  prog = glCreateProgram();
  glAttachShader(prog, shader(GL_VERTEX_SHADER, R"(#version 120
 varying vec3 n,p;
 void main(){
 p=vec3(gl_ModelViewMatrix*gl_Vertex);
 n=normalize(gl_NormalMatrix*gl_Normal);
 gl_Position=gl_ProjectionMatrix*vec4(p,1.);
 gl_TexCoord[0]=gl_MultiTexCoord0;
 })"));
  glAttachShader(prog, shader(GL_FRAGMENT_SHADER, R"(#version 120
 uniform sampler2D tex,lights;
 uniform vec3 sun,other;
 uniform float blocker;
 uniform int id;
 varying vec3 n,p;
 void main(){
 vec3 N=normalize(n),L=normalize(sun-p),V=normalize(-p);
 vec3 albedo=texture2D(tex,gl_TexCoord[0].st).rgb;
 float d=dot(other-p,L);
 float shadow=(d>0. && d<length(sun-p))?smoothstep(blocker*.72,blocker*1.12,length(other-p-L*d)):1.;
 float diffuse=max(dot(N,L),0.)*shadow;
 vec3 c=albedo*(.21+1.17*diffuse);
 if(id==1){
 c+=texture2D(lights,gl_TexCoord[0].st).rgb*(1.-smoothstep(0.,.23,diffuse));
 c+=vec3(.1,.38,.83)*pow(1.-max(dot(N,V),0.),3.)*(.16+diffuse);
 c+=vec3(.5)*pow(max(dot(normalize(L+V),N),0.),46.)*diffuse;
 }
 if(id==0)c=albedo*(1.28-.32*dot(N,V));
 gl_FragColor=vec4(c,1.);
 })"));
  glLinkProgram(prog);
  GLint ok;
  glGetProgramiv(prog, GL_LINK_STATUS, &ok);
  if (!ok)
    throw runtime_error("GLSL link");
}
void key(int k) {
  if (k == 'R') {
    picked = -1;
    mode = 0;
    yaw = -.72;
  }
  if (k == 'E') {
    mode = (mode + 1) % 3;
    yaw = mode == 1 ? -1.04 : -.72;
    zoom = 1;
  }
}
void click(float x, float y) {
  auto unproject = [&](float z) {
    auto h = glm::inverse(vp) * glm::vec4(x / 640 - 1, 1 - y / 360, z, 1);
    return V(h) / h.w;
  };
  V o = unproject(-1), ray = glm::normalize(unproject(.9) - o);
  float best = 1e6;
  picked = -1;
  for (int i = 0; i < 3; i++) {
    V q = pos[i] - o;
    float d = glm::dot(q, ray),
          disc = d * d - glm::dot(q, q) + radius[i] * radius[i];
    if (disc >= 0 && d > 0 && d - sqrt(disc) < best) {
      best = d - sqrt(disc);
      picked = i;
    }
  }
}
void draw() {
  sky({.003, .01, .038}, {.017, .048, .096});
  stars(1);
  float a = mode ? 0 : t * .18,
        b = mode ? (mode == 1 ? pi : 0) : t * .92f + 1.3f;
  pos[1] = {5 * cos(a), 0, 5 * sin(a)};
  pos[2] = pos[1] + V(1.6 * cos(b), 0, 1.6 * sin(b));
  camera(mode ? pos[1] : V(0), mode ? 5 : 13);
  glDisable(GL_LIGHTING);
  glm::mat4 view, P;
  glGetFloatv(GL_MODELVIEW_MATRIX, &view[0][0]);
  glGetFloatv(GL_PROJECTION_MATRIX, &P[0][0]);
  vp = P * view;
  for (int i : {0, 1}) {
    color(0x508bb0, .57);
    glBegin(GL_LINE_LOOP);
    for (int j = 0; j < 180; j++) {
      float q = j * pi / 90;
      vertex(pos[i] + (i ? 1.6f : 5.f) * V(cos(q), 0, sin(q)));
    }
    glEnd();
  }
  glUseProgram(prog);
  auto loc = [](const char *s) { return glGetUniformLocation(prog, s); };
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, night);
  glUniform1i(loc("lights"), 1);
  glActiveTexture(GL_TEXTURE0);
  glUniform3fv(loc("sun"), 1, &view[3].x);
  for (int i = 0; i < 3; i++) {
    int other = i == 1 ? 2 : 1;
    auto p = view * glm::vec4(pos[other], 1);
    glUniform3fv(loc("other"), 1, &p.x);
    glUniform1f(loc("blocker"), radius[other]);
    glUniform1i(loc("id"), i);
    glBindTexture(GL_TEXTURE_2D, maps[i]);
    push(pos[i]);
    rot(t * (i == 1 ? 32 : 9));
    sphere({}, radius[i], 0xffffff, 96);
    pop();
  }
  glUseProgram(0);
  controls("02   /   " + string(mode == 0   ? "SOLAR SYSTEM"
                                : mode == 1 ? "SOLAR ECLIPSE"
                                            : "LUNAR ECLIPSE"),
           "Click  Identify     E  Eclipse     SPACE  Pause     Drag  Orbit    "
           " Wheel  Zoom     R  Reset");
  if (picked >= 0) {
    auto p = vp * glm::vec4(pos[picked], 1);
    if (p.w > 0) {
      rect(640 * (1 + p.x / p.w) - 44, 360 * (1 - p.y / p.w) - 20, 88, 39,
           0x071121, .88);
      text(640 * (1 + p.x / p.w) - 30, 360 * (1 - p.y / p.w) - 17,
           names[picked], 24);
    }
  }
}
