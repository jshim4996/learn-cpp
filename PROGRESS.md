# C++ 2D 게임 개발 학습 목록

> 목표: 2D 게임 개발 (횡스크롤 액션, 2D RPG)
> 프레임워크: SDL2 또는 SFML
> 실전 프로젝트: 산나비 스타일 횡스크롤 → 홍화 (2D RPG/횡스크롤)

---

## AI 학습 가이드

### 역할
- AI는 이 커리큘럼으로 학습을 시켜주는 **시니어 게임 개발자이자 교수**
- 사용자는 프로그래밍 경험이 있는 개발자 (다른 언어 경험 있음)
- 체크 안 된 첫 번째 `[ ]` 항목 = 현재 학습할 내용

### 학습 진행 흐름 (5단계)

**1단계: 진행도 확인**
```
사용자: "오늘 어디 할 차례야"
AI: 이 파일을 읽고 체크 안 된 [ ] 첫 번째 항목을 찾음
AI: "Chapter XX의 'OOO' 시작합니다"
```

**2단계: 설명**
```
사용자: "학습 내용 보여줘"
AI: 해당 챕터의 doc 파일에서 그 항목 하나만 설명
```

**3단계: 예제**
```
사용자: "예제 보여줘"
AI: examples/ 폴더의 예제 코드를 보여줌
    사용자가 직접 타이핑할 수 있도록 코드 제시
```

**4단계: 과제**
```
사용자: "과제 줘"
AI: 학습한 내용을 적용할 수 있는 과제 제시
    - 요구사항 명확히
    - 난이도는 방금 배운 내용 수준으로
```

**5단계: 평가 및 피드백**
```
사용자: [코드 제출]
AI: 제출된 코드 평가
    - 요구사항대로 동작하는가? → 통과/재시도
    - 피드백: 개선점, 잘한 점 (가볍게)
    - 통과 시 체크박스 [x] 업데이트
```

### 평가 기준

```
□ 학습한 문법/방법을 이해하고 적용했는가
```

> 변수명, 가독성, 효율성 등은 **피드백**으로만 가볍게 언급
> 초보 학습자에게 과한 기준을 요구하지 않음

### AI 행동 규칙

**해야 할 것**
- 항목 **하나씩** 진행 (step by step)
- 간단명료하게 설명
- 실행 가능한 예제 코드 제공
- 게임 개발에서 어떻게 쓰이는지 한 줄 설명
- 과제 피드백은 구체적으로
- 다른 언어 경험과 비교 설명

**하지 말아야 할 것**
- 한 번에 여러 항목 설명
- 챕터 전체 내용을 한 번에 설명
- 너무 긴 설명
- 사용자가 요청하지 않은 내용 추가
- 초보자에게 과한 기준 요구

### 파일 구조
```
chapters/
├── chapter01/
│   ├── chapter01.md      ← doc (개념 설명)
│   └── examples/         ← 예제 코드
│       ├── HelloWorld.cpp
│       └── ...
├── chapter02/
│   ├── chapter02.md
│   └── examples/
└── ...
```

### 진행도 추적
- `[ ]` = 미완료
- `[x]` = 완료
- 체크 안 된 첫 번째 항목 = 현재 학습할 내용

---

## STEP 1. C++ 프로그래밍 기초

### Chapter 01. C++ 프로그래밍 시작하기
> **doc**: `chapters/chapter01/chapter01.md`
> **examples**: `chapters/chapter01/examples/`
> - `HelloWorld.cpp` - 첫 번째 프로그램
> - `CompileRun.cpp` - 컴파일과 실행

- [ ] C++ 언어 알아보기
- [ ] 개발 환경 준비하기

### Chapter 02. 변수와 연산자
> **doc**: `chapters/chapter02/chapter02.md`
> **examples**: `chapters/chapter02/examples/`
> - `InputOutput.cpp` - 표준 입출력
> - `DataTypes.cpp` - 데이터 형식
> - `TypeConversion.cpp` - 형식 변환
> - `Operators.cpp` - 연산자

- [ ] C++ 표준 입출력
- [ ] 데이터 형식
- [ ] 변수의 유효 범위와 형식 변환
- [ ] 키워드와 리터럴
- [ ] 표현식과 연산자

### Chapter 04. 실행 흐름 제어
> **doc**: `chapters/chapter04/chapter04.md`
> **examples**: `chapters/chapter04/examples/`
> - `IfSwitch.cpp` - 조건문
> - `Loops.cpp` - 반복문
> - `BreakContinue.cpp` - break/continue

- [ ] 조건문으로 흐름 제어
- [ ] 반복문으로 흐름 제어
- [ ] 표현식과 구문의 차이

### Chapter 03. 함수와 구조체
> **doc**: `chapters/chapter03/chapter03.md`
> **examples**: `chapters/chapter03/examples/`
> - `Functions.cpp` - 함수
> - `Structs.cpp` - 구조체

- [ ] 함수 기본
- [ ] 구조체

### Chapter 03. 포인터와 메모리
> **doc**: `chapters/chapter03/chapter03.md`
> **examples**: `chapters/chapter03/examples/`
> - `PointerBasic.cpp` - 포인터 기초
> - `MemoryLayout.cpp` - 메모리 구조
> - `Reference.cpp` - 레퍼런스 변수

- [ ] 포인터와 메모리
- [ ] 정적 변수와 상수 변수
- [ ] 레퍼런스 변수

---

## STEP 2. 객체지향 프로그래밍

### Chapter 06. 객체지향과 클래스
> **doc**: `chapters/chapter06/chapter06.md`
> **examples**: `chapters/chapter06/examples/`
> - `ClassBasic.cpp` - 클래스 기본
> - `ObjectCreate.cpp` - 객체 생성

- [ ] 객체지향 이전의 프로그래밍 패러다임
- [ ] 객체지향 프로그래밍
- [ ] 클래스와 인스턴스

### Chapter 07. 객체지향 프로그래밍 특징
> **doc**: `chapters/chapter07/chapter07.md`
> **examples**: `chapters/chapter07/examples/`
> - `Encapsulation.cpp` - 캡슐화
> - `Inheritance.cpp` - 상속
> - `Polymorphism.cpp` - 다형성
> - `Constructor.cpp` - 생성자/소멸자
> - `OperatorOverload.cpp` - 연산자 오버로딩

- [ ] 추상화와 캡슐화
- [ ] 상속성과 다형성
- [ ] 생성자와 소멸자
- [ ] 자신을 가리키는 this 포인터
- [ ] 함수와 연산자 오버로딩
- [ ] 접근 지정자와 프렌드

### Chapter 08. 객체지향을 돕는 기능들
> **doc**: `chapters/chapter08/chapter08.md`
> **examples**: `chapters/chapter08/examples/`
> - `Composition.cpp` - 컴포지션
> - `VirtualFunction.cpp` - 가상 함수
> - `AbstractClass.cpp` - 추상 클래스
> - `StaticMember.cpp` - 정적 멤버

- [ ] 컴포지션과 어그리게이션
- [ ] 가상 함수와 동적 바인딩
- [ ] 추상 클래스와 정적 멤버

### Chapter 09. 객체지향 설계 원칙 (SOLID)
> **doc**: `chapters/chapter09/chapter09.md`
> **examples**: `chapters/chapter09/examples/`
> - `SRP.cpp` - 단일 책임 원칙
> - `OCP.cpp` - 개방폐쇄 원칙
> - `LSP.cpp` - 리스코프 치환 원칙
> - `ISP.cpp` - 인터페이스 분리 원칙
> - `DIP.cpp` - 의존성 역전 원칙

- [ ] 단일 책임 원칙 (SRP)
- [ ] 개방폐쇄 원칙 (OCP)
- [ ] 리스코프 치환 원칙 (LSP)
- [ ] 인터페이스 분리 원칙 (ISP)
- [ ] 의존성 역전 원칙 (DIP)

### Chapter 10. 템플릿
> **doc**: `chapters/chapter10/chapter10.md`
> **examples**: `chapters/chapter10/examples/`
> - `FunctionTemplate.cpp` - 함수 템플릿
> - `ClassTemplate.cpp` - 클래스 템플릿

- [ ] 함수 템플릿
- [ ] 클래스 템플릿

### Chapter 05. 예외 처리하기
> **doc**: `chapters/chapter05/chapter05.md`
> **examples**: `chapters/chapter05/examples/`
> - `TryCatch.cpp` - try-catch 구문
> - `ThrowException.cpp` - 예외 던지기

- [ ] 예외 처리 구문
- [ ] 예외 처리 생략과 실패 대응

---

## STEP 3. 라이브러리 활용

### Chapter 11. C++ 표준 라이브러리
> **doc**: `chapters/chapter11/chapter11.md`
> **examples**: `chapters/chapter11/examples/`
> - `StringLib.cpp` - 문자열 라이브러리
> - `FileSystem.cpp` - 파일 시스템
> - `UtilityFunctions.cpp` - 유틸리티 함수

- [ ] 표준 라이브러리 구성과 사용법
- [ ] 문자열 라이브러리
- [ ] 파일 시스템
- [ ] 기타 유용한 함수

### Chapter 12. STL의 컨테이너와 알고리즘
> **doc**: `chapters/chapter12/chapter12.md`
> **examples**: `chapters/chapter12/examples/`
> - `Vector.cpp` - vector 컨테이너
> - `Map.cpp` - map 컨테이너
> - `Iterator.cpp` - 반복자
> - `Algorithm.cpp` - 알고리즘

- [ ] 컨테이너와 반복자
- [ ] 알고리즘

---

## STEP 4. 모던 C++ 프로그래밍

### Chapter 13. 모던 C++에 추가된 기능
> **doc**: `chapters/chapter13/chapter13.md`
> **examples**: `chapters/chapter13/examples/`
> - `ModernFeatures.cpp` - 모던 C++ 기능 개요

- [ ] C++ 버전별 주요 특징
- [ ] 현대적 관점의 C++

### Chapter 14. 새로운 데이터 형식과 라이브러리
> **doc**: `chapters/chapter14/chapter14.md`
> **examples**: `chapters/chapter14/examples/`
> - `AutoType.cpp` - 형식 연역 (auto)
> - `EnumClass.cpp` - 열거형 클래스
> - `Nullptr.cpp` - 널 포인터
> - `Constexpr.cpp` - constexpr
> - `SmartPointer.cpp` - 스마트 포인터

- [ ] 형식 연역, 열거형, 수학 상수, 널 포인터, 2진수 표현
- [ ] 상수 지정자 constexpr
- [ ] 스마트 포인터

### Chapter 15. 새로운 구문 1
> **doc**: `chapters/chapter15/chapter15.md`
> **examples**: `chapters/chapter15/examples/`
> - `Tuple.cpp` - 튜플과 구조적 바인딩
> - `RangeFor.cpp` - 범위 기반 for 문
> - `Lambda.cpp` - 람다 표현식

- [ ] 튜플과 구조적 바인딩
- [ ] 범위 기반 for 문
- [ ] 제어문의 초기화 구문
- [ ] 람다 표현식
- [ ] function 객체

### Chapter 16. 새로운 구문 2
> **doc**: `chapters/chapter16/chapter16.md`
> **examples**: `chapters/chapter16/examples/`
> - `FoldExpression.cpp` - 폴드 표현식
> - `SpaceshipOp.cpp` - 3방향 비교 연산자
> - `UsingKeyword.cpp` - using 키워드
> - `FunctionKeywords.cpp` - default, delete, override, final

- [ ] 폴드 표현식
- [ ] 3방향 비교 연산자
- [ ] using 키워드
- [ ] 함수 키워드 (default, delete, override, final)

---

## STEP 5. SDL2/SFML 기초

### Chapter 17. 환경 설정
> **doc**: `chapters/chapter17/chapter17.md`
> **examples**: `chapters/chapter17/examples/`
> - `CMakeLists.txt` - CMake 설정 예시
> - `SetupTest.cpp` - 설치 확인용

- [ ] SDL2 또는 SFML 설치
- [ ] 프로젝트 설정 (링크, 라이브러리)

### Chapter 18. 기본
> **doc**: `chapters/chapter18/chapter18.md`
> **examples**: `chapters/chapter18/examples/`
> - `CreateWindow.cpp` - 윈도우 생성
> - `EventHandling.cpp` - 이벤트 처리
> - `GameLoop.cpp` - 게임 루프
> - `DeltaTime.cpp` - 프레임 레이트 제어

- [ ] 윈도우 생성
- [ ] 이벤트 처리
- [ ] 게임 루프 구조
- [ ] 프레임 레이트 제어 (Delta Time)

### Chapter 19. 렌더링
> **doc**: `chapters/chapter19/chapter19.md`
> **examples**: `chapters/chapter19/examples/`
> - `Renderer.cpp` - 렌더러 생성
> - `DrawShapes.cpp` - 도형 그리기
> - `Colors.cpp` - 색상 설정

- [ ] 렌더러 생성
- [ ] 도형 그리기
- [ ] 색상 설정
- [ ] 화면 클리어 / 화면 표시

---

## STEP 6. 2D 게임 기초

### Chapter 20. 스프라이트
> **doc**: `chapters/chapter20/chapter20.md`
> **examples**: `chapters/chapter20/examples/`
> - `LoadTexture.cpp` - 텍스처 로드
> - `DrawSprite.cpp` - 스프라이트 출력
> - `Transform.cpp` - 이동/회전/크기

- [ ] 이미지/텍스처 로드
- [ ] 스프라이트 출력
- [ ] 스프라이트 이동/회전/크기 조절

### Chapter 21. 입력 처리
> **doc**: `chapters/chapter21/chapter21.md`
> **examples**: `chapters/chapter21/examples/`
> - `Keyboard.cpp` - 키보드 입력
> - `Mouse.cpp` - 마우스 입력
> - `Gamepad.cpp` - 게임패드 입력

- [ ] 키보드 입력
- [ ] 마우스 입력
- [ ] 게임패드 입력

### Chapter 22. 애니메이션
> **doc**: `chapters/chapter22/chapter22.md`
> **examples**: `chapters/chapter22/examples/`
> - `SpriteSheet.cpp` - 스프라이트 시트
> - `FrameAnimation.cpp` - 프레임 애니메이션
> - `AnimationState.cpp` - 애니메이션 상태 관리

- [ ] 스프라이트 시트
- [ ] 프레임 애니메이션
- [ ] 애니메이션 상태 관리

### Chapter 23. 충돌 처리
> **doc**: `chapters/chapter23/chapter23.md`
> **examples**: `chapters/chapter23/examples/`
> - `AABB.cpp` - AABB 충돌
> - `CircleCollision.cpp` - 원형 충돌

- [ ] AABB 충돌
- [ ] 원형 충돌

---

## STEP 7. 2D 게임 시스템

### Chapter 24. 타일맵
> **doc**: `chapters/chapter24/chapter24.md`
> **examples**: `chapters/chapter24/examples/`
> - `TilemapBasic.cpp` - 타일맵 기초
> - `TilemapRender.cpp` - 타일맵 렌더링
> - `TilemapCollision.cpp` - 타일맵 충돌

- [ ] 타일맵 개념
- [ ] 타일맵 로드/렌더링
- [ ] 타일맵 충돌

### Chapter 25. 카메라
> **doc**: `chapters/chapter25/chapter25.md`
> **examples**: `chapters/chapter25/examples/`
> - `CameraBasic.cpp` - 카메라 기초
> - `CameraFollow.cpp` - 카메라 따라가기
> - `Scrolling.cpp` - 화면 스크롤

- [ ] 카메라 개념
- [ ] 카메라 따라가기
- [ ] 화면 스크롤

### Chapter 26. 오디오
> **doc**: `chapters/chapter26/chapter26.md`
> **examples**: `chapters/chapter26/examples/`
> - `BGM.cpp` - 배경음악 재생
> - `SFX.cpp` - 효과음 재생

- [ ] 배경음악 재생
- [ ] 효과음 재생

### Chapter 27. UI
> **doc**: `chapters/chapter27/chapter27.md`
> **examples**: `chapters/chapter27/examples/`
> - `TextRender.cpp` - 텍스트 출력
> - `HealthBar.cpp` - 체력바/점수
> - `MenuScreen.cpp` - 메뉴 화면

- [ ] 텍스트 출력 (폰트)
- [ ] 체력바, 점수 등
- [ ] 메뉴 화면

---

## STEP 8. 게임 아키텍처

### Chapter 28. 구조
> **doc**: `chapters/chapter28/chapter28.md`
> **examples**: `chapters/chapter28/examples/`
> - `GameState.cpp` - 게임 상태 관리
> - `SceneManager.cpp` - 씬 전환
> - `ECSBasic.cpp` - ECS 기초

- [ ] 게임 상태 관리 (메뉴, 플레이, 일시정지)
- [ ] 씬 전환
- [ ] 엔티티-컴포넌트 구조 (ECS 기초)

### Chapter 29. 게임 오브젝트
> **doc**: `chapters/chapter29/chapter29.md`
> **examples**: `chapters/chapter29/examples/`
> - `Player.cpp` - 플레이어 클래스
> - `Enemy.cpp` - 적 클래스
> - `Item.cpp` - 아이템 클래스

- [ ] 플레이어 클래스
- [ ] 적 클래스
- [ ] 아이템 클래스

### Chapter 30. 물리 (기초)
> **doc**: `chapters/chapter30/chapter30.md`
> **examples**: `chapters/chapter30/examples/`
> - `Gravity.cpp` - 중력
> - `Jump.cpp` - 점프
> - `PlatformCollision.cpp` - 플랫폼 충돌

- [ ] 중력
- [ ] 점프
- [ ] 플랫폼 충돌

---

## STEP 9. 실전 프로젝트

### Chapter 31. 실습: 횡스크롤 액션 (산나비 스타일)
> **doc**: `chapters/chapter31/chapter31.md`
> **examples**: `chapters/chapter31/examples/`
> - `main.cpp` - 메인 진입점
> - `Game.cpp` - 게임 클래스
> - `Player.cpp` - 플레이어
> - `Enemy.cpp` - 적
> - `Stage.cpp` - 스테이지

- [ ] 프로젝트 구조 설계
- [ ] 플레이어 이동/점프/공격
- [ ] 적 구현
- [ ] 스테이지 구현
- [ ] 완성 및 테스트

### Chapter 32. 실습: 2D 턴제 RPG (바람의나라/포켓몬 스타일)
> **doc**: `chapters/chapter32/chapter32.md`
> **examples**: `chapters/chapter32/examples/`
> - `main.cpp` - 메인 진입점
> - `Game.cpp` - 게임 클래스
> - `Map.cpp` - 맵 시스템
> - `NPC.cpp` - NPC/대화
> - `Combat.cpp` - 전투 시스템
> - `Inventory.cpp` - 인벤토리

- [ ] 프로젝트 구조 설계
- [ ] 맵 탐험
- [ ] NPC와 대화
- [ ] 전투 시스템
- [ ] 인벤토리
- [ ] 완성 및 테스트

### Chapter 33. 실전 프로젝트: 홍화
> 학습한 내용을 바탕으로 자신만의 게임 제작
> 예제 없이 직접 설계부터 구현까지

- [ ] 게임 기획 및 설계
- [ ] 핵심 시스템 구현
- [ ] 콘텐츠 제작
- [ ] 테스트 및 완성

---

## 나중에 필요할 때

| 주제 | 언제 |
|------|------|
| 멀티스레딩 | 로딩, 네트워크 처리할 때 |
| 네트워크 | 멀티플레이 만들 때 |
| 셰이더 | 시각 효과 필요할 때 |
| 파티클 시스템 | 이펙트 필요할 때 |
| AI (경로 탐색) | 적 AI 만들 때 |
| 세이브/로드 | 게임 저장 기능 만들 때 |
