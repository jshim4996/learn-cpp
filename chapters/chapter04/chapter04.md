# Chapter 04. 실행 흐름 제어

> 조건문과 반복문으로 프로그램의 흐름을 제어

---

## 학습 목표
- if, switch 조건문 사용
- for, while 반복문 사용
- break, continue 제어
- 표현식과 구문의 차이 이해

---

## 04-1. 조건문으로 흐름 제어

### if 문
```cpp
int hp = 30;

if (hp <= 0) {
    std::cout << "Game Over" << std::endl;
} else if (hp < 30) {
    std::cout << "위험!" << std::endl;
} else {
    std::cout << "안전" << std::endl;
}
```

### 삼항 연산자
```cpp
int hp = 50;
std::string status = (hp > 0) ? "생존" : "사망";
```

### switch 문
```cpp
int key = 1;

switch (key) {
    case 1:
        std::cout << "공격" << std::endl;
        break;
    case 2:
        std::cout << "방어" << std::endl;
        break;
    default:
        std::cout << "대기" << std::endl;
}
```

---

## 04-2. 반복문으로 흐름 제어

### for 문
```cpp
// 기본 for
for (int i = 0; i < 10; i++) {
    std::cout << i << std::endl;
}

// 배열 순회
int arr[] = {1, 2, 3, 4, 5};
for (int i = 0; i < 5; i++) {
    std::cout << arr[i] << std::endl;
}
```

### while 문
```cpp
int count = 0;
while (count < 5) {
    std::cout << count << std::endl;
    count++;
}
```

### do-while 문
```cpp
int input;
do {
    std::cout << "1~10 입력: ";
    std::cin >> input;
} while (input < 1 || input > 10);
```

### break와 continue
```cpp
for (int i = 0; i < 10; i++) {
    if (i == 3) continue;  // 3 건너뛰기
    if (i == 7) break;     // 7에서 종료
    std::cout << i << std::endl;
}
// 출력: 0, 1, 2, 4, 5, 6
```

---

## 04-3. 표현식과 구문의 차이

### 표현식 (Expression)
값을 반환하는 코드

```cpp
5 + 3          // 8 반환
x = 10         // 10 반환
x > 5          // true/false 반환
func()         // 함수 반환값
```

### 구문 (Statement)
실행 단위, 세미콜론으로 끝남

```cpp
int x = 10;              // 선언문
x = x + 1;               // 대입문
if (x > 5) { ... }       // 조건문
for (...) { ... }        // 반복문
return 0;                // 반환문
```

### 게임 루프에서의 활용
```cpp
bool isRunning = true;

while (isRunning) {
    // 입력 처리
    if (/* 종료 키 */) {
        isRunning = false;
        break;
    }

    // 업데이트
    // 렌더링
}
```

---

## 실무 포인트
> 게임 루프는 `while (isRunning)` 형태가 기본.
> switch문은 상태 머신(FSM) 구현에 유용.

---

## 예제 파일
- `examples/IfSwitch.cpp` - 조건문
- `examples/Loops.cpp` - 반복문
- `examples/BreakContinue.cpp` - break/continue

---

## 다음 단계
→ Chapter 05: 예외 처리하기
