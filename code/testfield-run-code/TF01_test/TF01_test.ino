// TF-01 REV I 시험 코드 (홀센서 없는 판 · 속도 선택 · 점 맞춤/0점 복귀)
// 시리얼 모니터 115200 · 보내는 글자:
//   g 계속 돌기(앞으로) / s 멈춤(붙잡음)
//   n 다음 점까지 (중간에 멈춰 있었으면 가장 가까운 앞 점에 딱 맞춰 섬)
//   b 이전 점까지 (뒤로)
//   r 딱 한 바퀴(360°) 돌고 멈춤 (시작한 자리로 돌아옴)
//   h 0점으로 돌아가기 (가까운 쪽으로 돌아서 point 0 에 섬)
//   z 지금 자리를 0점으로 / p 지금 위치 보기
//   속도: 1=1rpm 2=2rpm 3=5rpm 4=10rpm 5=20rpm 6=30rpm 7=60rpm (멈춘 상태에서)
const int PUL_A = 3, DIR_A = 4, PUL_B = 5, DIR_B = 6;
const bool A_REV = true;             // 두 모터가 마주 보고 있어 A 방향을 뒤집음 (H-3에서 확인)
const int REV = 6400;                // 1/32 마이크로스텝 기준 한 바퀴 펄스 수
const int PT = 200;                  // 한 점 = 200 펄스 = 11.25°
const int RPMS[7] = {1, 2, 5, 10, 20, 30, 60};

unsigned long halfUs = 2344;         // 펄스 반주기 (2 rpm = 2344 us)
int rpm = 2;
int cnt = 0;                         // 이번 바퀴 안의 펄스 수 (0 ~ 6399)
long revs = 0, left = 0;             // revs: 완료한 바퀴 수, left: 남은 펄스
int dir = 1;                         // 1 앞으로, -1 뒤로
bool homing = false;
char mode = 's';                     // s 멈춤, g 계속, m 정해진 만큼 이동

void setRpm(int r) {
  rpm = r;
  halfUs = 60000000UL / ((unsigned long)REV * (unsigned long)r * 2UL);
  Serial.print("speed "); Serial.print(rpm); Serial.println(" rpm");
}

void setDir(int d) {
  dir = d;
  bool fwd = (d > 0);
  digitalWrite(DIR_B, fwd ? HIGH : LOW);
  digitalWrite(DIR_A, (fwd ^ A_REV) ? HIGH : LOW);
  delayMicroseconds(50);             // 방향 바꾼 뒤 드라이버가 알아챌 시간
}

void pulse() {
  digitalWrite(PUL_A, HIGH); digitalWrite(PUL_B, HIGH); delayMicroseconds(halfUs);
  digitalWrite(PUL_A, LOW);  digitalWrite(PUL_B, LOW);  delayMicroseconds(halfUs);
}

void report() {
  Serial.print("rev "); Serial.print(revs);
  Serial.print("  point "); Serial.print(cnt / PT); Serial.print(" / 32  ");
  Serial.print(cnt * 360.0 / REV, 2); Serial.print(" deg");
  if (cnt % PT != 0) Serial.print("  (점 사이에 멈춤 -> n 또는 b 로 맞추기)");
  Serial.print("  ("); Serial.print(rpm); Serial.println(" rpm)");
}

void moveSteps(int d, long steps) {
  if (steps <= 0) { report(); return; }
  setDir(d); left = steps; mode = 'm';
}

void setup() {
  pinMode(PUL_A, OUTPUT); pinMode(DIR_A, OUTPUT);
  pinMode(PUL_B, OUTPUT); pinMode(DIR_B, OUTPUT);
  Serial.begin(115200);
  setDir(1);
  Serial.println("g=go s=stop n=next point b=back point r=one turn h=go to zero z=set zero p=position | speed 1..7");
  setRpm(6);                         // 기본 2 rpm = 한 바퀴 30초
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's') { mode = 's'; homing = false; report(); }
    else if (c == 'p') report();
    else if (mode != 's') {
      if (c != '\n' && c != '\r') Serial.println("stop first (s)");
    }
    else if (c == 'g') { setDir(1); mode = 'g'; }
    else if (c == 'n') moveSteps(1, PT - (cnt % PT));
    else if (c == 'r') { Serial.println("one turn..."); moveSteps(1, REV); }
    else if (c == 'b') { int r = cnt % PT; moveSteps(-1, r ? r : PT); }
    else if (c == 'h') {
      homing = true;
      if (cnt == 0) { revs = 0; homing = false; Serial.println("already at ZERO"); }
      else if (cnt <= REV / 2) moveSteps(-1, cnt);
      else moveSteps(1, REV - cnt);
    }
    else if (c == 'z') { revs = 0; cnt = 0; Serial.println("ZERO  point 0 / 32"); }
    else if (c >= '1' && c <= '7') setRpm(RPMS[c - '1']);
  }
  if (mode == 's') return;            // 멈춤: 드라이버 전류로 붙잡은 상태

  pulse();
  if (dir > 0) {
    if (++cnt == REV) { cnt = 0; revs++; if (mode == 'g') { Serial.print("1 바퀴 완료  rev "); Serial.println(revs); } }
  } else {
    if (cnt == 0) { cnt = REV; revs--; }
    cnt--;
  }
  if (mode == 'm' && --left == 0) {
    mode = 's';
    if (homing) { revs = 0; homing = false; Serial.print("ZERO  "); }
    report();
  }
}
