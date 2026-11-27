# Door-security-system
The door security system with ESP32 

## State Machine FSM

```mermaid
stateDiagram-v2
    [*] --> SLEEP

    SLEEP --> ACTIVE : Presence detected 
    ACTIVE --> SLEEP : No presence > 15s

    ACTIVE --> ACCESS_DENIED : Invalid RFID UID
    ACCESS_DENIED --> ACTIVE : After 2s

    ACTIVE --> UNLOCKED : Valid RFID UID
    UNLOCKED --> ACTIVE : Timeout 5s (door not opened)
    UNLOCKED --> DOOR_OPEN : Reed switch opened (HIGH)

    DOOR_OPEN --> DOOR_CLOSED : Reed switch closed (LOW)
    DOOR_CLOSED --> ACTIVE : After 2s

    state "ALARM (Forced Entry)" as TAMPER
    SLEEP --> TAMPER : Reed switch opened without authorizaton
    ACTIVE --> TAMPER : Reed switch opened without authorization
```
