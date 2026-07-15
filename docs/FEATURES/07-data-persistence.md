# FEATURE-07: 데이터 영속성 처리

> 미션1(`DataPersistence-UMJA-3228` PoC)과 미션2(`SampleOrderSystem-UMJA-3228`)가 공유하는 요구사항. PDF 정의: "application을 다시 실행해도 데이터를 유지할 수 있는 성질".

## 요구사항
- 팀(개인)이 선택한 방식(파일, JSON, DB 등)으로 데이터를 저장·불러오는 구조를 구현한다.
- 저장 대상 엔티티: Sample, Order, (필요 시) ProductionJob/생산 큐 상태.
- CRUD를 포함해야 한다 (Create/Read/Update/Delete — 단, 도메인 특성상 Sample/Order의 Delete는 실제 요구사항에는 없으므로 PoC 검증 목적의 범용 Repository 계층에서만 지원하고, 실제 SampleOrderSystem 비즈니스 로직에서는 사용하지 않을 수 있음).
- 애플리케이션을 재시작해도 이전에 저장된 데이터가 그대로 유지되어야 한다 (파일 재로드 검증 필수).

## 채택 방식 (초안 — `docs/DECISIONS/0001-json-library.md` 참고)
- 저장 포맷: JSON 파일
- 라이브러리 후보: `nlohmann/json` (헤더 온리, C++17 호환, CMake `FetchContent`로 통합 용이)
- 파일 구조 초안:
  - `data/samples.json` — Sample 배열
  - `data/orders.json` — Order 배열
  - `data/production_queue.json` — 생산 큐(선택, 또는 orders.json에서 상태로 파생 가능하면 생략 검토)

## Repository 패턴 (미션2 한정, MVC의 Model 계층과 연동)
- `ISampleRepository`, `IOrderRepository` 인터페이스로 추상화하여 DIP(의존 역전) 준수.
- 구현체: `JsonSampleRepository`, `JsonOrderRepository`.
- 테스트 시 실제 파일 I/O 대신 임시 디렉토리 사용 또는 in-memory 구현체로 대체 가능하도록 설계 (테스트 용이성).

## 완료 기준 (DoD)
- 저장 → 프로세스 종료 → 재실행 → 동일 데이터 조회 시나리오가 수동/자동 테스트로 검증된다.
- 파일이 없거나 손상된 경우(빈 파일, 잘못된 JSON) 크래시 없이 빈 상태로 초기화하거나 명확한 에러를 안내한다.
- 동시 쓰기 충돌은 이 시스템의 범위 밖으로 간주한다 (단일 프로세스, 콘솔 순차 입력 전제).
