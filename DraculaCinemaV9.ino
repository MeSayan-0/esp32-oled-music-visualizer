/*
 * =========================================================================
 *  Original supplied sketch credited to SAYAN HAZRA; V9 opaque lyric card adaptation of supplied Gemini-generated code.
 *  SH1106 1.3" I2C OLED Kinetic Typography & 3D Procedural Visualizer Engine
 * =========================================================================
 *  HARDWARE:
 *   Board : ESP32 Dev Module
 *   OLED  : SH1106 1.3" I2C (128x64) -> SDA: GPIO 21 | SCL: GPIO 22 | VCC: 3.3V
 *   LEDs  : 4x LEDs + 220R -> GPIO 25, 26, 32, 33
 * =========================================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>
#include <string.h>

// =========================================================================
//  DISPLAY & HARDWARE CONFIG
// =========================================================================
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define OLED_ADDR    0x3C

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET, 400000, 400000);

#define CX (SCREEN_WIDTH  / 2)
#define CY (SCREEN_HEIGHT / 2)

#define LED1_PIN 25
#define LED2_PIN 26
#define LED3_PIN 32
#define LED4_PIN 33
static constexpr bool ENABLE_LEDS = false; // true only if four LEDs are wired
static constexpr bool AUTO_START = true;
static constexpr bool LOOP_PLAYBACK = false;
static constexpr bool INCLUDE_REFRAIN = true;
static constexpr int LYRIC_PADDING_X = 4;
static constexpr int LYRIC_PADDING_Y = 3;
static constexpr uint32_t FRAME_US = 33333; // target 30 FPS
static const uint8_t LED_PINS[4] = { LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN };

int   ledCurrent[4]  = {0, 0, 0, 0};
int   ledTarget[4]   = {0, 0, 0, 0};
float ledPhase       = 0.0f;
int   ledTick        = 0;

// =========================================================================
//  15 PROCEDURAL BACKGROUND MODES
// =========================================================================
enum BackgroundMode {
  BG_PLASMA_TUNNEL = 0, // 0: Tunnel + Simulated EQ + Shockwaves
  BG_3D_CUBE,           // 1: True 3D Rotating Wireframe Cube
  BG_3D_DNA,            // 2: Depth-Sorted 3D Double Helix
  BG_MATRIX_RAIN,       // 3: Cyberpunk Digital Rain
  BG_SYNTH_GRID,        // 4: 3D Perspective Synthwave Horizon
  BG_STAR_WARP,         // 5: Hyperspace 3D Star Streaks
  BG_LISSAJOUS,         // 6: Oscilloscope Harmonic Knot
  BG_HYPNO_SPIRAL,      // 7: Multi-Arm Archimedean Spiral
  BG_TESLA_COIL,        // 8: High-Voltage Arc Discharges
  BG_RADAR_SONAR,       // 9: Rotating Sweep + Blips
  BG_PARTICLE_BURST,    // 10: Gravity Physics Particles
  BG_CRT_GLITCH,        // 11: Analog Scanlines + Tears
  BG_VORTEX, BG_BLACK_HOLE, BG_TESSERACT
};

// =========================================================================
//  ANIMATION STATE VARIABLES
// =========================================================================
BackgroundMode currentBg       = BG_PLASMA_TUNNEL;
int            lastLyricIdx    = -1;
unsigned long  songStartTime   = 0;
unsigned long  lastFrameMicros = 0;
unsigned long  TOTAL_LOOP_TIME = 0;
unsigned long lyricEnd = 0;
uint32_t pausedAt = 0;
bool playing = AUTO_START;
GFXcanvas1 textCanvas(128, 32);
uint8_t ink[64][16], trail[64][16];

// 1. Plasma Tunnel & EQ
float tunnelAngle = 0.0f;
#define NUM_RINGS 6
float ringRadii[NUM_RINGS];
#define NUM_BARS 16
float barHeights[NUM_BARS], targetHeights[NUM_BARS];
struct { float radius; bool active; } shockwave = {0.0f, false};

// 2. 3D Cube
float cubeAngleX = 0.0f, cubeAngleY = 0.0f, cubeAngleZ = 0.0f;
const float cubeVerts[8][3] = {
  {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
  {-1,-1, 1}, {1,-1, 1}, {1,1, 1}, {-1,1, 1}
};
const uint8_t cubeEdges[12][2] = {
  {0,1},{1,2},{2,3},{3,0},
  {4,5},{5,6},{6,7},{7,4},
  {0,4},{1,5},{2,6},{3,7}
};

// 3. 3D DNA
float dnaPhase = 0.0f;

// 4. Matrix Rain
#define NUM_DROPS 21
struct MatrixDrop {
  float y;
  float speed;
  uint8_t len;
} rain[NUM_DROPS];

// 5. Synthwave Grid
float gridScroll = 0.0f;

// 6. Star Warp
#define NUM_STARS 45
struct Star { float x, y, z, pz; } stars[NUM_STARS];

// 7. Lissajous
float lissPhase = 0.0f;

// 8. Hypno Spiral
float spiralAngle = 0.0f;

// 9. Tesla Coil
#define MAX_ARCS 6
#define ARC_PTS  8
struct TeslaArc {
  int px[ARC_PTS], py[ARC_PTS];
  int framesLeft;
  bool active;
} arcs[MAX_ARCS];

// 10. Radar Sonar
float radarAngle = 0.0f;

// 11. Particles
#define NUM_PARTICLES 32
struct Particle {
  float x, y, vx, vy, life, maxLife;
  bool active;
} particles[NUM_PARTICLES];
float spawnAccum = 0.0f;

// 12. CRT Glitch
int  glitchOffset[8];
bool glitchActive[8];

// =========================================================================
//  TEXT EFFECTS & LYRIC TIMELINE
// =========================================================================
enum TextEffect {
  EFF_NONE = 0,
  EFF_POP,         // Smooth cubic scale-down impact
  EFF_BOUNCE,      // Damped harmonic bounce
  EFF_SHAKE,       // High-frequency jitter
  EFF_INVERT,      // Full screen flash + double border
  EFF_GLITCH,      // Chromatic ghost echo + horizontal slice
  EFF_DROP_SLAM,   // Massive drop zoom + shockwave
  EFF_TYPEWRITER   // Character-by-character reveal with cursor
};

struct Lyric {
  unsigned long delayBeforeMs;
  unsigned long durationMs;
  const char*   word;
  TextEffect    effect;
  uint8_t       size;
  unsigned long startTime;
};

Lyric lyrics[] = {
  // Phrase 1
  {   0, 300, "The",      EFF_NONE,       2, 0 },
  {   0, 300, "morning",  EFF_POP,        2, 0 },
  {   0, 300, "light",    EFF_NONE,       2, 0 },
  {   0, 300, "is",       EFF_NONE,       2, 0 },
  {   0, 300, "turning",  EFF_NONE,       2, 0 },
  { 100, 500, "BLUE",     EFF_INVERT,     3, 0 },
  // Phrase 2
  {   0, 300, "the",      EFF_NONE,       2, 0 },
  {   0, 300, "feeling",  EFF_BOUNCE,     2, 0 },
  {   0, 300, "is",       EFF_NONE,       2, 0 },
  {   0, 800, "BIZARRE",  EFF_TYPEWRITER, 2, 0 },
  // Phrase 3
  { 200, 300, "The",      EFF_NONE,       2, 0 },
  {   0, 300, "night",    EFF_POP,        2, 0 },
  {   0, 300, "is",       EFF_NONE,       2, 0 },
  {   0, 300, "almost",   EFF_NONE,       2, 0 },
  {   0, 500, "over",     EFF_NONE,       2, 0 },
  // Phrase 4
  { 200, 300, "I",        EFF_NONE,       2, 0 },
  {   0, 300, "still",    EFF_BOUNCE,     2, 0 },
  {   0, 300, "don't",    EFF_NONE,       2, 0 },
  {   0, 300, "know",     EFF_NONE,       2, 0 },
  {   0, 200, "where",    EFF_NONE,       2, 0 },
  {   0, 200, "you",      EFF_NONE,       2, 0 },
  {   0, 600, "ARE",      EFF_SHAKE,      3, 0 },
  // Phrase 5
  { 200, 300, "The",      EFF_NONE,       2, 0 },
  {   0, 400, "shadows",  EFF_GLITCH,     2, 0 },
  {   0, 300, "yeah",     EFF_NONE,       2, 0 },
  {   0, 300, "they",     EFF_NONE,       2, 0 },
  {   0, 300, "keep",     EFF_NONE,       2, 0 },
  {   0, 300, "me",       EFF_NONE,       2, 0 },
  {   0, 300, "pretty",   EFF_POP,        2, 0 },
  {   0, 300, "like",     EFF_NONE,       2, 0 },
  {   0, 300, "a",        EFF_NONE,       2, 0 },
  {   0, 300, "movie",    EFF_NONE,       2, 0 },
  {   0, 800, "STAR",     EFF_INVERT,     3, 0 },
  // Phrase 6
  { 300, 500, "Daylight", EFF_TYPEWRITER, 2, 0 },
  {   0, 300, "makes",    EFF_NONE,       2, 0 },
  {   0, 300, "me",       EFF_NONE,       2, 0 },
  {   0, 300, "feel",     EFF_BOUNCE,     2, 0 },
  {   0, 200, "like",     EFF_NONE,       2, 0 },
  // THE DROP
  { 100,2800, "DRACULA",  EFF_DROP_SLAM,  3, 0 },
  {0,450,"In", EFF_NONE, 2, 0},
  {0,250,"the", EFF_NONE, 2, 0},
  {0,650,"end", EFF_NONE, 2, 0},
  {0,400,"I", EFF_NONE, 2, 0},
  {0,450,"hope", EFF_NONE, 2, 0},
  {0,350,"it's", EFF_NONE, 2, 0},
  {0,500,"you", EFF_NONE, 2, 0},
  {0,300,"and", EFF_NONE, 2, 0},
  {0,750,"ME", EFF_POP, 2, 0},
  {150,350,"In", EFF_NONE, 2, 0},
  {0,250,"the", EFF_NONE, 2, 0},
  {0,850,"darkness", EFF_POP, 2, 0},
  {0,350,"I", EFF_NONE, 2, 0},
  {0,450,"would", EFF_NONE, 2, 0},
  {0,750,"never", EFF_NONE, 2, 0},
  {0,900,"LEAVE", EFF_POP, 2, 0},
};
const int verseLyrics = 39;
const int numLyrics = INCLUDE_REFRAIN ? sizeof(lyrics) / sizeof(Lyric) : verseLyrics;

// =========================================================================
//  MATH & EASING HELPERS
// =========================================================================
inline float easeOutCubic(float t) {
  float f = t - 1.0f;
  return f * f * f + 1.0f;
}

void triggerShockwave() {
  shockwave.active = true;
  shockwave.radius = 4.0f;
}

void triggerParticleBurst(int count, float speedMult) {
  int spawned = 0;
  for (int i = 0; i < NUM_PARTICLES && spawned < count; i++) {
    if (particles[i].active) continue;
    particles[i].x       = CX + random(-8, 9);
    particles[i].y       = CY + random(-8, 9);
    float angle          = random(0, 628) / 100.0f;
    float spd            = (random(15, 65) / 10.0f) * speedMult;
    particles[i].vx      = cosf(angle) * spd;
    particles[i].vy      = sinf(angle) * spd - 1.0f;
    particles[i].maxLife = random(35, 85) / 100.0f; // seconds
    particles[i].life    = particles[i].maxLife;
    particles[i].active  = true;
    spawned++;
  }
}

// =========================================================================
//  LED ENGINE
// =========================================================================
void writeLEDs() {
  if (!ENABLE_LEDS) return;
  for (int i = 0; i < 4; i++) {
    analogWrite(LED_PINS[i], constrain(ledCurrent[i], 0, 255));
  }
}

void updateLEDs(float dt, BackgroundMode bg, TextEffect eff, bool active) {
  if (!ENABLE_LEDS) return;
  ledPhase += dt * (active ? 6.0f : 2.5f);
  ledTick++;

  if (eff == EFF_INVERT) {
    for (int i = 0; i < 4; i++) ledCurrent[i] = 255;
    writeLEDs(); return;
  }
  if (eff == EFF_DROP_SLAM) {
    int waveIdx = (ledTick / 2) % 4;
    for (int i = 0; i < 4; i++) {
      ledCurrent[i] = (i == waveIdx) ? 255 : 40;
    }
    writeLEDs(); return;
  }

  for (int i = 0; i < 4; i++) {
    float wave = sinf(ledPhase + i * 1.2f);
    int val = (int)(127.0f + 127.0f * wave);
    if (!active) val /= 3;
    ledCurrent[i] += (val - ledCurrent[i]) / 3;
  }
  writeLEDs();
}

void ledBootSequence() {
  if (!ENABLE_LEDS) return;
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) analogWrite(LED_PINS[j], (j == i) ? 255 : 0);
      delay(45);
    }
    for (int i = 2; i >= 1; i--) {
      for (int j = 0; j < 4; j++) analogWrite(LED_PINS[j], (j == i) ? 255 : 0);
      delay(45);
    }
  }
  for (int j = 0; j < 4; j++) analogWrite(LED_PINS[j], 0);
}

// =========================================================================
//  BASE PROCEDURAL VISUALIZERS (DELTA-TIME)
// =========================================================================

// 0. Plasma Tunnel + Simulated EQ
void drawPlasmaTunnel(float dt, TextEffect eff, bool active) {
  float speed = (eff == EFF_DROP_SLAM) ? 260.0f : (active ? 95.0f : 40.0f);
  tunnelAngle += dt * 2.2f;

  int cx = CX + ((eff == EFF_SHAKE || eff == EFF_DROP_SLAM) ? random(-3, 4) : 0);
  int cy = CY + ((eff == EFF_SHAKE || eff == EFF_DROP_SLAM) ? random(-3, 4) : 0);

  // Rotating perspective rails
  for (int k = 0; k < 6; k++) {
    float a = tunnelAngle + k * ((float)PI / 3.0f);
    display.drawLine(cx + (int)(cosf(a) * 5),   cy + (int)(sinf(a) * 5),
                     cx + (int)(cosf(a) * 110), cy + (int)(sinf(a) * 110), SH110X_WHITE);
  }

  // Expanding tunnel rings
  for (int i = 0; i < NUM_RINGS; i++) {
    ringRadii[i] += speed * dt;
    if (ringRadii[i] > 105.0f) ringRadii[i] -= 105.0f;
    int r = (int)ringRadii[i];
    if (r > 3) display.drawCircle(cx, cy, r, SH110X_WHITE);
  }

  // Bottom EQ Spectrum
  int barW = SCREEN_WIDTH / NUM_BARS;
  for (int i = 0; i < NUM_BARS; i++) {
    if (random(100) < 45) {
      if (active) {
        targetHeights[i] = (eff == EFF_DROP_SLAM) ? random(20, 38) : random(7, 20);
      } else {
        targetHeights[i] = random(2, 7);
      }
    }
    barHeights[i] += (targetHeights[i] - barHeights[i]) * constrain(dt * 18.0f, 0.0f, 1.0f);
    int h = (int)barHeights[i];
    display.fillRect(i * barW + 1, SCREEN_HEIGHT - h, barW - 2, h, SH110X_WHITE);
  }
}

// 1. True 3D Rotating Wireframe Cube
void draw3DCube(float dt, TextEffect eff, bool active) {
  float rotSpd = (eff == EFF_DROP_SLAM) ? 4.5f : (active ? 2.2f : 0.9f);
  cubeAngleX += rotSpd * dt;
  cubeAngleY += rotSpd * 1.3f * dt;
  cubeAngleZ += rotSpd * 0.7f * dt;

  float scale = (eff == EFF_DROP_SLAM) ? 26.0f : (active ? 21.0f : 17.0f);
  int projX[8], projY[8];

  float sx = sinf(cubeAngleX), cx = cosf(cubeAngleX);
  float sy = sinf(cubeAngleY), cy = cosf(cubeAngleY);
  float sz = sinf(cubeAngleZ), cz = cosf(cubeAngleZ);

  for (int i = 0; i < 8; i++) {
    float x = cubeVerts[i][0];
    float y = cubeVerts[i][1];
    float z = cubeVerts[i][2];

    // Rotate X
    float y1 = y * cx - z * sx;
    float z1 = y * sx + z * cx;
    // Rotate Y
    float x2 = x * cy + z1 * sy;
    float z2 = -x * sy + z1 * cy;
    // Rotate Z
    float x3 = x2 * cz - y1 * sz;
    float y3 = x2 * sz + y1 * cz;

    float fov = 3.2f / (3.2f + z2);
    projX[i] = CX + (int)(x3 * scale * fov * 1.35f);
    projY[i] = CY + (int)(y3 * scale * fov);
  }

  for (int e = 0; e < 12; e++) {
    int a = cubeEdges[e][0];
    int b = cubeEdges[e][1];
    display.drawLine(projX[a], projY[a], projX[b], projY[b], SH110X_WHITE);
  }
}

// 2. Depth-Cued 3D DNA Double Helix
void draw3DDNA(float dt, TextEffect eff, bool active) {
  float spd = (eff == EFF_DROP_SLAM) ? 8.0f : (active ? 4.2f : 1.8f);
  dnaPhase += spd * dt;
  float amp = active ? 22.0f : 16.0f;

  for (int x = 4; x < SCREEN_WIDTH - 4; x += 6) {
    float t  = (x * 0.065f) + dnaPhase;
    float s1 = sinf(t);
    float c1 = cosf(t); // depth indicator

    int y1 = CY + (int)(amp * s1);
    int y2 = CY - (int)(amp * s1);

    // Draw rung
    if (c1 > 0) {
      display.drawLine(x, y1, x, y2, SH110X_WHITE);
      display.fillCircle(x, y1, 2, SH110X_WHITE);
      display.drawCircle(x, y2, 1, SH110X_WHITE);
    } else {
      for (int y = min(y1, y2); y <= max(y1, y2); y += 3) {
        display.drawPixel(x, y, SH110X_WHITE);
      }
      display.drawCircle(x, y1, 1, SH110X_WHITE);
      display.fillCircle(x, y2, 2, SH110X_WHITE);
    }
  }
}

// 3. Cyberpunk Matrix Digital Rain
void drawMatrixRain(float dt, TextEffect eff, bool active) {
  float mult = (eff == EFF_DROP_SLAM) ? 2.8f : (active ? 1.5f : 0.8f);
  for (int i = 0; i < NUM_DROPS; i++) {
    rain[i].y += rain[i].speed * mult * dt;
    if (rain[i].y - rain[i].len * 4 > SCREEN_HEIGHT) {
      rain[i].y     = random(-20, 0);
      rain[i].speed = random(35, 95);
      rain[i].len   = random(5, 13);
    }
    int x = i * 6 + 2;
    int headY = (int)rain[i].y;
    for (int k = 0; k < rain[i].len; k++) {
      int py = headY - k * 3;
      if (py >= 0 && py < SCREEN_HEIGHT) {
        if (k == 0) display.fillRect(x, py, 2, 2, SH110X_WHITE);
        else        display.drawPixel(x, py, SH110X_WHITE);
      }
    }
  }
}

// 4. 3D Perspective Synthwave Horizon Grid
void drawSynthGrid(float dt, TextEffect eff, bool active) {
  float spd = (eff == EFF_DROP_SLAM) ? 3.5f : (active ? 1.8f : 0.7f);
  gridScroll += spd * dt;
  if (gridScroll >= 1.0f) gridScroll -= 1.0f;

  int horizonY = 24;
  display.drawFastHLine(0, horizonY, SCREEN_WIDTH, SH110X_WHITE);

  // Retro wireframe sun
  display.drawCircle(CX, horizonY, 14, SH110X_WHITE);
  display.fillRect(CX - 15, horizonY + 1, 31, 15, SH110X_BLACK);
  display.drawFastHLine(0, horizonY, SCREEN_WIDTH, SH110X_WHITE);

  // Radiating perspective floor lines
  for (int i = -6; i <= 6; i++) {
    display.drawLine(CX + i * 6, horizonY, CX + i * 24, SCREEN_HEIGHT, SH110X_WHITE);
  }

  // Scrolling horizontal depth lines (exponential spacing)
  for (int row = 0; row < 6; row++) {
    float norm = (row + gridScroll) / 6.0f;
    int y = horizonY + (int)(norm * norm * (SCREEN_HEIGHT - horizonY));
    if (y >= horizonY && y < SCREEN_HEIGHT) {
      display.drawFastHLine(0, y, SCREEN_WIDTH, SH110X_WHITE);
    }
  }
}

// 5. Hyperspace 3D Star Warp
void drawStarWarp(float dt, TextEffect eff, bool active) {
  float warpSpeed = (eff == EFF_DROP_SLAM) ? 240.0f : (active ? 120.0f : 45.0f);

  for (int i = 0; i < NUM_STARS; i++) {
    stars[i].pz = stars[i].z;
    stars[i].z -= warpSpeed * dt;
    if (stars[i].z <= 1.0f) {
      stars[i].x  = random(-CX, CX);
      stars[i].y  = random(-CY, CY);
      stars[i].z  = SCREEN_WIDTH;
      stars[i].pz = stars[i].z;
    }
    int sx  = (int)((stars[i].x / stars[i].z)  * SCREEN_WIDTH)  + CX;
    int sy  = (int)((stars[i].y / stars[i].z)  * SCREEN_HEIGHT) + CY;
    int psx = (int)((stars[i].x / stars[i].pz) * SCREEN_WIDTH)  + CX;
    int psy = (int)((stars[i].y / stars[i].pz) * SCREEN_HEIGHT) + CY;

    if (sx >= 0 && sx < SCREEN_WIDTH && sy >= 0 && sy < SCREEN_HEIGHT) {
      display.drawLine(psx, psy, sx, sy, SH110X_WHITE);
    }
  }
}

// 6. Oscilloscope Lissajous Knot
void drawLissajous(float dt, TextEffect eff, bool active) {
  lissPhase += dt * (active ? 2.6f : 1.1f);
  int prevX = -1, prevY = -1;
  float rx = active ? 54.0f : 42.0f;
  float ry = active ? 27.0f : 21.0f;

  for (float t = 0.0f; t <= 6.29f; t += 0.14f) {
    int x = CX + (int)(sinf(3.0f * t + lissPhase) * rx);
    int y = CY + (int)(sinf(2.0f * t) * ry);
    if (prevX >= 0) display.drawLine(prevX, prevY, x, y, SH110X_WHITE);
    prevX = x; prevY = y;
  }
}

// 7. Hypno Spiral
void drawHypnoSpiral(float dt, TextEffect eff, bool active) {
  float spd = (eff == EFF_DROP_SLAM) ? 8.0f : (active ? 4.0f : 1.6f);
  spiralAngle += spd * dt;

  for (int arm = 0; arm < 3; arm++) {
    float offset = arm * (2.0f * (float)PI / 3.0f);
    int prevX = CX, prevY = CY;
    for (float t = 0.2f; t < 5.6f; t += 0.28f) {
      float a = t + spiralAngle + offset;
      float r = t * 5.8f;
      int x = CX + (int)(cosf(a) * r);
      int y = CY + (int)(sinf(a) * r);
      display.drawLine(prevX, prevY, x, y, SH110X_WHITE);
      prevX = x; prevY = y;
    }
  }
}

// 8. Tesla Coil Arcs
void generateArc(int idx) {
  float baseAngle = random(0, 628) / 100.0f;
  arcs[idx].px[0] = CX;
  arcs[idx].py[0] = CY;
  float len = random(24, 58);
  for (int i = 1; i < ARC_PTS; i++) {
    float frac = (float)i / (ARC_PTS - 1);
    float a = baseAngle + (random(-100, 101) / 100.0f) * 0.55f * (1.0f - frac);
    arcs[idx].px[i] = CX + (int)(cosf(a) * frac * len);
    arcs[idx].py[i] = CY + (int)(sinf(a) * frac * len);
  }
  arcs[idx].framesLeft = random(2, 5);
  arcs[idx].active = true;
}

void drawTeslaCoil(float dt, TextEffect eff, bool active) {
  int chance = (eff == EFF_DROP_SLAM || eff == EFF_INVERT) ? 80 : (active ? 45 : 15);
  if (random(100) < chance) {
    for (int i = 0; i < MAX_ARCS; i++) {
      if (!arcs[i].active) { generateArc(i); break; }
    }
  }
  for (int i = 0; i < MAX_ARCS; i++) {
    if (!arcs[i].active) continue;
    for (int j = 0; j < ARC_PTS - 1; j++) {
      display.drawLine(arcs[i].px[j], arcs[i].py[j], arcs[i].px[j+1], arcs[i].py[j+1], SH110X_WHITE);
    }
    arcs[i].framesLeft--;
    if (arcs[i].framesLeft <= 0) arcs[i].active = false;
  }
  display.drawCircle(CX, CY, active ? 7 : 4, SH110X_WHITE);
}

// 9. Radar Sonar Sweep
void drawRadarSonar(float dt, TextEffect eff, bool active) {
  radarAngle += dt * (active ? 4.5f : 2.0f);
  display.drawCircle(CX, CY, 14, SH110X_WHITE);
  display.drawCircle(CX, CY, 29, SH110X_WHITE);
  display.drawFastHLine(CX - 32, CY, 65, SH110X_WHITE);
  display.drawFastVLine(CX, CY - 31, 63, SH110X_WHITE);

  int sx = CX + (int)(cosf(radarAngle) * 30);
  int sy = CY + (int)(sinf(radarAngle) * 30);
  display.drawLine(CX, CY, sx, sy, SH110X_WHITE);
  display.fillCircle(CX + (int)(cosf(radarAngle - 0.3f) * 20),
                     CY + (int)(sinf(radarAngle - 0.3f) * 20), 2, SH110X_WHITE);
}

// 10. Gravity Particle Burst
// 11. CRT Glitch Scanlines
void drawCRTGlitch(float dt, TextEffect eff, bool active) {
  for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
    display.drawFastHLine(0, y, SCREEN_WIDTH, SH110X_WHITE);
  }
  int intensity = (eff == EFF_DROP_SLAM) ? 35 : (active ? 18 : 6);
  for (int i = 0; i < 8; i++) {
    if (glitchActive[i]) {
      display.fillRect(glitchOffset[i], i * 8, random(16, 64), 3, SH110X_WHITE);
    }
    if (random(100) < intensity) {
      glitchActive[i] = !glitchActive[i];
      glitchOffset[i] = random(0, SCREEN_WIDTH - 64);
    }
  }
}

// =========================================================================
//  SETUP
// =========================================================================

// =========================================================================
// V8: time-based 3D scenes and pixel typography
// =========================================================================
void drawVortex(float t) {
  for (int ring=0;ring<10;ring++) {
    float depth=fmodf(ring/10.0f+t*.8f,1.0f);
    float r=4+depth*depth*95;
    float spin=t*1.8f+depth*2.6f;
    int px=0,py=0;
    for(int k=0;k<=8;k++) {
      float a=spin+k*PI/4;
      int x=64+int(cosf(a)*r+10*sinf(t*2+depth*4));
      int y=32+int(sinf(a)*r*.65f);
      if(k) display.drawLine(px,py,x,y,SH110X_WHITE);
      if(k%2==0 && ring%2==0) display.drawLine(64,32,x,y,SH110X_WHITE);
      px=x;py=y;
    }
  }
}
void drawBlackHole(float t) {
  for(int k=0;k<5;k++) {
    int px=64,py=32;
    for(int j=0;j<42;j++) {
      float r=7+j*1.7f;
      float a=k*2*PI/5+j*.17f+t*3.3f;
      int x=64+int(r*cosf(a)), y=32+int(.57f*r*sinf(a));
      if(j) display.drawLine(px,py,x,y,SH110X_WHITE);
      px=x;py=y;
    }
  }
  display.fillCircle(64,32,8,SH110X_BLACK);
  display.drawCircle(64,32,9,SH110X_WHITE);
}
void drawTesseract(float t) {
  int x[16],y[16];
  for(int i=0;i<16;i++) {
    float a=(i&1)?1:-1,b=(i&2)?1:-1,c=(i&4)?1:-1,d=(i&8)?1:-1;
    float u=a*cosf(t)-d*sinf(t), w=a*sinf(t)+d*cosf(t);
    float v=b*cosf(t*.8f)-c*sinf(t*.8f), z=b*sinf(t*.8f)+c*cosf(t*.8f);
    float k=3.8f/(3.8f+w); u*=k;v*=k;z*=k;
    float q=u*cosf(t*.7f)-z*sinf(t*.7f), zz=u*sinf(t*.7f)+z*cosf(t*.7f);
    float f=4.5f/(4.5f+zz);
    x[i]=64+int(q*f*18); y[i]=32+int(v*f*15);
  }
  for(int i=0;i<16;i++) for(int bit=0;bit<4;bit++) if(!(i&(1<<bit)))
    display.drawLine(x[i],y[i],x[i|(1<<bit)],y[i|(1<<bit)],SH110X_WHITE);
}
void renderImpactLayer(float dt) {
  if(shockwave.active) {
    int r=int(shockwave.radius);
    display.drawCircle(64,32,r,SH110X_WHITE);
    display.drawCircle(64,32,r+2,SH110X_WHITE);
    shockwave.radius+=340*dt;
    if(shockwave.radius>100) shockwave.active=false;
  }
  for(int i=0;i<NUM_PARTICLES;i++) {
    Particle &p=particles[i]; if(!p.active) continue;
    float ox=p.x,oy=p.y;
    p.x+=p.vx*30*dt;p.y+=p.vy*30*dt;p.vy+=9.8f*dt;p.life-=dt;
    if(p.life<=0||p.x<0||p.x>=128||p.y<0||p.y>=64){p.active=false;continue;}
    display.drawLine(int(ox),int(oy),int(p.x),int(p.y),SH110X_WHITE);
    if(p.life>p.maxLife*.65f) display.fillCircle(int(p.x),int(p.y),1,SH110X_WHITE);
  }
}
inline void markPixel(uint8_t mask[64][16],int x,int y) {
  if(x>=0&&x<128&&y>=0&&y<64) mask[y][x>>3]|=uint8_t(1<<(x&7));
}
inline bool hasPixel(const uint8_t mask[64][16],int x,int y) {
  return x>=0&&x<128&&y>=0&&y<64&&(mask[y][x>>3]&(1<<(x&7)));
}
// Render each character independently. Inverse mapping avoids holes during rotation.
void glyph(char ch,float cx,float cy,float sx,float sy,float angle,int slice) {
  textCanvas.fillScreen(0);textCanvas.setTextSize(1);textCanvas.setTextColor(1);
  textCanvas.setTextWrap(false);textCanvas.setCursor(0,0);textCanvas.write(uint8_t(ch));
  float co=cosf(angle),si=sinf(angle);
  int radius=int(5*fmaxf(sx,sy))+4;
  for(int y=max(0,int(cy)-radius);y<=min(63,int(cy)+radius);y++) {
    for(int x=max(0,int(cx)-radius-4);x<=min(127,int(cx)+radius+4);x++) {
      int shift=slice ? ((y/3)%2? slice:-slice) : 0;
      float dx=x-cx-shift,dy=y-cy;
      int u=int(floorf((co*dx+si*dy)/sx+3));
      int v=int(floorf((-si*dx+co*dy)/sy+4));
      if(u>=0&&u<6&&v>=0&&v<8&&textCanvas.getPixel(u,v)) markPixel(ink,x,y);
    }
  }
}
void renderTypography(const Lyric& l,int idx,float progress,uint32_t now) {
  memset(ink,0,sizeof(ink));memset(trail,0,sizeof(trail));
  int n=strlen(l.word); if(!n) return;
  bool heavy=l.effect==EFF_INVERT||l.effect==EFF_DROP_SLAM||l.effect==EFF_SHAKE;
  float base=fminf(heavy?4.2f:3.5f,116.0f/(6*n));
  float elapsed=progress*l.durationMs;
  float entry=fminf(1,elapsed/fminf(165.0f,l.durationMs*.42f));
  float q=1-easeOutCubic(entry);
  int mode=idx%7;
  int visible=n;
  if(l.effect==EFF_TYPEWRITER) visible=min(n,1+int(progress*n*1.8f));
  if(l.effect==EFF_DROP_SLAM) mode=6;
  for(int i=0;i<visible;i++) {
    float delay=(mode==5)?i*.025f:0;
    float p=constrain((entry-delay)/(1-delay),0.0f,1.0f);
    float e=1-easeOutCubic(p);
    float x=64+(i-(n-1)*.5f)*6*base,y=31;
    float sx=base,sy=base,ang=0;
    switch(mode) {
      case 0:x-=e*48;break;
      case 1:x+=e*48;break;
      case 2:y-=e*29;break;
      case 3:y+=e*29;break;
      case 4:ang=e*.85f; sx*=1+.45f*e;sy*=1-.35f*e;break;
      case 5:y+=(i%2?1:-1)*e*26;ang=(i%2?1:-1)*e*.6f;break;
      case 6:{float zoom=1+.9f*q; x=64+(x-64)*zoom;sx*=zoom;sy*=zoom;break;}
    }
    if(l.effect==EFF_POP){sx*=1+.22f*q;sy*=1+.22f*q;}
    if(l.effect==EFF_BOUNCE)y-=12*q*fabsf(cosf(entry*PI*2));
    if(l.effect==EFF_SHAKE||l.effect==EFF_DROP_SLAM){x+=3*q*sinf(elapsed*.10f);y+=3*q*cosf(elapsed*.12f);}
    int slice=l.effect==EFF_GLITCH?int(5*q):0;
    glyph(l.word[i],x,y,sx,sy,ang,slice);
  }
  // Break selected long words into drifting pixels just before their cut.
  if (l.durationMs>=500 && l.effect!=EFF_DROP_SLAM && progress>.86f) {
    float d=(progress-.86f)/.14f;
    memset(trail,0,sizeof(trail));
    for(int y=0;y<64;y++) for(int x=0;x<128;x++) if(hasPixel(ink,x,y)) {
      unsigned h=unsigned(x*73+y*151+idx*37);
      if((h%100)<int(d*72)) {
        int dx=int(d*(int(h%19)-9)),dy=int(d*(int((h/7)%17)-8));
        markPixel(trail,x+dx,y+dy);
      } else markPixel(trail,x,y);
    }
    memcpy(ink,trail,sizeof(ink));memset(trail,0,sizeof(trail));
  }
  // Render decorative reactions BEFORE the opaque foreground card.
  // Small animated eye reaction on the long keyword hold; never a permanent panel.
  if(l.effect==EFF_DROP_SLAM && progress>.55f) {
    int blink=(int(now/110)%13==0)?1:3;
    display.fillTriangle(48,9,60,12,48,12+blink,SH110X_WHITE);
    display.fillTriangle(80,9,68,12,80,12+blink,SH110X_WHITE);
    for(int k=0;k<2;k++) {
      int x=k?107:21,y=52+int(3*sinf(now*.014f+k));
      int wing=int(4*sinf(now*.018f+k));
      display.fillTriangle(x,y,x-9,y-4-wing,x-5,y+3,SH110X_WHITE);
      display.fillTriangle(x,y,x+9,y-4-wing,x+5,y+3,SH110X_WHITE);
    }
  }
  // Measure the transformed glyphs, including entry motion and disintegration.
  // A single opaque black card masks every background layer inside its bounds.
  int left=128, right=-1, top=64, bottom=-1;
  for(int y=0;y<64;y++) for(int x=0;x<128;x++) {
    if(hasPixel(ink,x,y)) {
      left=min(left,x); right=max(right,x);
      top=min(top,y); bottom=max(bottom,y);
    }
  }
  if(right<left || bottom<top) return;
  left=max(0,left-LYRIC_PADDING_X); right=min(127,right+LYRIC_PADDING_X);
  top=max(0,top-LYRIC_PADDING_Y); bottom=min(63,bottom+LYRIC_PADDING_Y);
  int w=right-left+1, h=bottom-top+1;
  // Square corners ensure the entire card is opaque, even at display edges.
  display.fillRect(left,top,w,h,SH110X_BLACK);
  display.drawRect(left,top,w,h,SH110X_WHITE);
  // Only glyph pixels are composited inside the card; no trails or particles.
  for(int y=top+1;y<bottom;y++) for(int x=left+1;x<right;x++) {
    if(hasPixel(ink,x,y)) display.drawPixel(x,y,SH110X_WHITE);
  }

}

void setup() {
  Serial.begin(115200);
  if (ENABLE_LEDS) for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    analogWrite(LED_PINS[i], 0);
  }

  Wire.begin(21, 22);
  Wire.setClock(400000);

  if (!display.begin(OLED_ADDR, true)) {
    while (true) {
      Serial.println("OLED not found; check address and wiring"); delay(1000);
    }
  }

  display.clearDisplay();
  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextWrap(false);

  // Initialize particles, stars, rain, rings
  for (int i = 0; i < NUM_STARS; i++) {
    stars[i] = {(float)random(-CX, CX), (float)random(-CY, CY), (float)random(1, SCREEN_WIDTH), 0};
    stars[i].pz = stars[i].z;
  }
  for (int i = 0; i < NUM_DROPS; i++) {
    rain[i] = {(float)random(-64, 0), (float)random(40, 100), (uint8_t)random(5, 13)};
  }
  for (int i = 0; i < NUM_RINGS; i++) ringRadii[i] = i * (105.0f / NUM_RINGS);
  for (int i = 0; i < NUM_BARS; i++)  barHeights[i] = targetHeights[i] = 2.0f;

  if (!textCanvas.getBuffer()) { Serial.println("Canvas allocation failed"); while(true) delay(1000); }
  // Precompute lyric timeline
  unsigned long t = 0;
  for (int i = 0; i < numLyrics; i++) {
    t += lyrics[i].delayBeforeMs;
    lyrics[i].startTime = t;
    t += lyrics[i].durationMs;
  }
  lyricEnd = t;
  TOTAL_LOOP_TIME = INCLUDE_REFRAIN ? 28500UL : t + 3000UL;

  ledBootSequence();
  songStartTime   = millis();
  lastFrameMicros = micros();
}

// =========================================================================
//  MAIN LOOP (30 FPS TARGET, DELTA-TIME ENGINE)
// =========================================================================
void loop() {
  unsigned long nowMicros = micros();
  float dt = (nowMicros - lastFrameMicros) / 1000000.0f;
  if (nowMicros - lastFrameMicros < FRAME_US) return;
  if (dt > 0.1f) dt = 0.1f;
  lastFrameMicros = nowMicros;

  while (Serial.available()) {
    char c = Serial.read();
    uint32_t pos = playing ? millis()-songStartTime : pausedAt;
    if (c=='R'||c=='r'||c=='G'||c=='g') { pos=0; playing=true; lastLyricIdx=-1; }
    else if (c=='P'||c=='p') playing=!playing;
    else if (c=='+') pos = (pos+100 < TOTAL_LOOP_TIME) ? pos+100 : TOTAL_LOOP_TIME;
    else if (c=='-') pos = pos>100 ? pos-100 : 0;
    else if (c=='T'||c=='t') { Serial.println(pos); continue; }
    else continue;
    pausedAt=pos; songStartTime=millis()-pos;
  }
  unsigned long now = playing ? millis() - songStartTime : pausedAt;
  if (now >= TOTAL_LOOP_TIME && !LOOP_PLAYBACK) {
    if (playing) { playing=false; pausedAt=TOTAL_LOOP_TIME; display.clearDisplay(); display.display(); }
    if (ENABLE_LEDS) { for(int i=0;i<4;i++) ledCurrent[i]=0; writeLEDs(); }
    return;
  }
  if (!playing) return;
  if (now >= TOTAL_LOOP_TIME) {
    songStartTime = millis();
    now = 0;
    lastLyricIdx = -1;
    currentBg = BG_PLASMA_TUNNEL;
    memset(particles,0,sizeof(particles)); shockwave.active=false;
  }

  display.clearDisplay();

  // Locate active lyric
  int activeIdx = -1;
  for (int i = 0; i < numLyrics; i++) {
    if (now >= lyrics[i].startTime && now < (lyrics[i].startTime + lyrics[i].durationMs)) {
      activeIdx = i;
      break;
    }
  }

  TextEffect currEff   = EFF_NONE;
  bool lyricActive     = (activeIdx != -1);
  float progress       = 0.0f;
  bool invertScreen    = false;

  if (lyricActive) {
    const Lyric& l = lyrics[activeIdx];
    currEff  = l.effect;
    progress = (float)(now - l.startTime) / (float)l.durationMs;

    // Scene choreography on lyric transitions
    if (activeIdx != lastLyricIdx) {
      if      (activeIdx <= 1)  currentBg = BG_PLASMA_TUNNEL;
      else if (activeIdx <= 4)  currentBg = BG_3D_CUBE;
      else if (activeIdx == 5)  currentBg = BG_TESLA_COIL;
      else if (activeIdx <= 7)  currentBg = BG_HYPNO_SPIRAL;
      else if (activeIdx == 8)  currentBg = BG_LISSAJOUS;
      else if (activeIdx == 9)  currentBg = BG_MATRIX_RAIN;
      else if (activeIdx <= 11) currentBg = BG_STAR_WARP;
      else if (activeIdx <= 14) currentBg = BG_SYNTH_GRID;
      else if (activeIdx <= 16) currentBg = BG_3D_DNA;
      else if (activeIdx <= 19) currentBg = BG_RADAR_SONAR;
      else if (activeIdx == 20) currentBg = BG_BLACK_HOLE;
      else if (activeIdx == 21) currentBg = BG_TESLA_COIL;
      else if (activeIdx <= 23) currentBg = BG_CRT_GLITCH;
      else if (activeIdx <= 27) currentBg = BG_TESSERACT;
      else if (activeIdx <= 31) currentBg = BG_3D_DNA;
      else if (activeIdx == 32) currentBg = BG_TESLA_COIL;
      else if (activeIdx <= 34) currentBg = BG_MATRIX_RAIN;
      else if (activeIdx <= 36) currentBg = BG_SYNTH_GRID;
      else if (activeIdx == 37) currentBg = BG_PARTICLE_BURST;
      else if (activeIdx == 38) currentBg = BG_VORTEX;
      else if (activeIdx <= 42) currentBg = BG_TESSERACT;
      else if (activeIdx <= 47) currentBg = BG_LISSAJOUS;
      else if (activeIdx <= 50) currentBg = BG_BLACK_HOLE;
      else currentBg = BG_3D_DNA;

      if (currEff == EFF_INVERT || currEff == EFF_DROP_SLAM || currEff == EFF_SHAKE) {
        triggerShockwave();
        triggerParticleBurst(18, 1.5f);
      }
      lastLyricIdx = activeIdx;
    }
  } else if (lastLyricIdx == numLyrics - 1) {
    currentBg = BG_PARTICLE_BURST;
  }

  // 1. Render Active Procedural Background
  switch (currentBg) {
    case BG_PLASMA_TUNNEL:  drawPlasmaTunnel(dt, currEff, lyricActive);  break;
    case BG_3D_CUBE:        draw3DCube(dt, currEff, lyricActive);        break;
    case BG_3D_DNA:         draw3DDNA(dt, currEff, lyricActive);         break;
    case BG_MATRIX_RAIN:    drawMatrixRain(dt, currEff, lyricActive);    break;
    case BG_SYNTH_GRID:     drawSynthGrid(dt, currEff, lyricActive);     break;
    case BG_STAR_WARP:      drawStarWarp(dt, currEff, lyricActive);      break;
    case BG_LISSAJOUS:      drawLissajous(dt, currEff, lyricActive);     break;
    case BG_HYPNO_SPIRAL:   drawHypnoSpiral(dt, currEff, lyricActive);   break;
    case BG_TESLA_COIL:     drawTeslaCoil(dt, currEff, lyricActive);     break;
    case BG_RADAR_SONAR:    drawRadarSonar(dt, currEff, lyricActive);    break;
    case BG_PARTICLE_BURST: break; // rendered in global layer below
    case BG_CRT_GLITCH:     drawCRTGlitch(dt, currEff, lyricActive);     break;
    case BG_VORTEX: drawVortex(now * .001f); break;
    case BG_BLACK_HOLE: drawBlackHole(now * .001f); break;
    case BG_TESSERACT: drawTesseract(now * .001f); break;
  }

  // Independent physics layer so bursts appear in every visualizer.
  if (currentBg == BG_PARTICLE_BURST) {
    spawnAccum += dt;
    if (spawnAccum > .12f) { spawnAccum=0; triggerParticleBurst(3,1.0f); }
  }
  renderImpactLayer(dt);
  if (lyricActive) renderTypography(lyrics[activeIdx], activeIdx, progress, now);
  display.invertDisplay(false); // no rapid full-screen flashing
  display.display();
  updateLEDs(dt, currentBg, currEff, lyricActive);
}