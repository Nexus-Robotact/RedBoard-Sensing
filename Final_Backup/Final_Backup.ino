#include <Pixy2.h>
Pixy2 pixy;

char grid[10];
int lastBlocks = -1;

void setup() {
  Serial.begin(115200);
  pixy.init();
}

// 승리 여부를 확인하는 함수
char checkWinner() {
  // 가로 승리 확인
  if (grid[1] != ' ' && grid[1] == grid[2] && grid[2] == grid[3]) return grid[1];
  if (grid[4] != ' ' && grid[4] == grid[5] && grid[5] == grid[6]) return grid[4];
  if (grid[7] != ' ' && grid[7] == grid[8] && grid[8] == grid[9]) return grid[7];

  // 세로 승리 확인
  if (grid[1] != ' ' && grid[1] == grid[4] && grid[4] == grid[7]) return grid[1];
  if (grid[2] != ' ' && grid[2] == grid[5] && grid[5] == grid[8]) return grid[2];
  if (grid[3] != ' ' && grid[3] == grid[6] && grid[6] == grid[9]) return grid[3];

  // 대각선 승리 확인
  if (grid[1] != ' ' && grid[1] == grid[5] && grid[5] == grid[9]) return grid[1];
  if (grid[3] != ' ' && grid[3] == grid[5] && grid[5] == grid[7]) return grid[3];

  return ' '; // 아직 승자 없음
}

void loop() {
  pixy.ccc.getBlocks();

  if (pixy.ccc.numBlocks != lastBlocks) {
    for(int i=1; i<=9; i++) grid[i] = ' '; 

    for (int i=0; i<pixy.ccc.numBlocks; i++) {
      int x = pixy.ccc.blocks[i].m_x;
      int y = pixy.ccc.blocks[i].m_y;
      int sig = pixy.ccc.blocks[i].m_signature;

      // 이전 단계에서 보정한 정밀 좌표 적용
      int col = (x < 100) ? 0 : (x < 165 ? 1 : 2);
      int row = (y < 80) ? 0 : (y < 120 ? 1 : 2);
      int pos = (row * 3) + col + 1;

      if (pos >= 1 && pos <= 9) {
        grid[pos] = (sig == 1) ? 'X' : 'O';
      }
    }

    // 화면 출력
    for(int i=0; i<20; i++) Serial.println(); 
    Serial.println("   [ TIC-TAC-TOE LIVE ]");
    Serial.println("         |     |     ");
    Serial.print("      "); Serial.print(grid[1]); Serial.print("  |  "); Serial.print(grid[2]); Serial.print("  |  "); Serial.println(grid[3]);
    Serial.println("    -----+-----+-----");
    Serial.print("      "); Serial.print(grid[4]); Serial.print("  |  "); Serial.print(grid[5]); Serial.print("  |  "); Serial.println(grid[6]);
    Serial.println("    -----+-----+-----");
    Serial.print("      "); Serial.print(grid[7]); Serial.print("  |  "); Serial.print(grid[8]); Serial.print("  |  "); Serial.println(grid[9]);
    Serial.println("         |     |     ");

    // 승리 판별 로직 호출
    char winner = checkWinner();
    if (winner != ' ') {
      Serial.println("\n***************************");
      if (winner == 'X') Serial.println("!!! [RED X] 승리 !!!");
      else Serial.println("!!! [GREEN O] 승리 !!!");
      Serial.println("***************************");
    } else if (pixy.ccc.numBlocks == 9) {
      Serial.println("\n>> 무승부입니다! <<");
    } else {
      Serial.println("\n Waiting for next move...");
    }

    lastBlocks = pixy.ccc.numBlocks;
  }
  delay(200); 
}

