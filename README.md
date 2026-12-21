# BenchLog — shared lab equipment

Find out which tools are available, who borrowed them, and where to return them.

![Console output from the demo](console.png)

## Run

```sh
clang++ -std=c++20 -Wall -Wextra main.cpp EquipmentUnit.cpp -o main
./main
```

1. **Add equipment**: enter a unique ID, type (1 Instrument or 2 Machine), name and location.
2. **Inventory**: see each item and its current borrower or Available status.
3. **Check out**: enter an ID and borrower.
4. **Check in**: enter the ID to make the item available.

Enter **0** to exit. Changes save automatically in `inventory.txt`. If no inventory exists, BenchLog reads equipment and borrowers from an existing `ledger.txt` without modifying it. Run one copy at a time. Keep borrower data private.

## Demo and tests

On Linux run `sh tests/run.sh`. It uses a temporary directory and fictional data from `tests/demo.txt`. For a walkthrough, add a Desktop mill (M1, Machine, West lab), check it out, show inventory, restart, check it in and show inventory again.

```mermaid
classDiagram
    EquipmentUnit <|-- Instrument
    EquipmentUnit <|-- Machine
    runtime_error <|-- LedgerException
    class EquipmentUnit {
        <<abstract>>
        -string id
        -string name
        -string location
        -string borrower
        +type() string*
        +checkOut(person)
        +checkIn()
        +display()
        +save(out)
    }
```
