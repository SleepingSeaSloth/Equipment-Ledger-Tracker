# BenchLog — shared lab equipment

Find out which tools are available, who borrowed them, and where to return them.


What was your motivation? Why did you build this project? I created a equipment ledger because I like keeping track of things such as equipments, tools, and what not. With some help I created a small ledger just to list things going in and out


What problem does it solve? It solves problems that can occur when not keeping track of equipment, I even recall a funny nurse reel of when they accidentally took a medicine home meaning they have to go back to work before someone marks it missing, that's a part of the reason I'd like to keep things listed, to make sure people put back things where they belong and know who used said equpment last


What did you learn? It's much more complicated to make this, I needed outside help to create this, looking through references and what I can use and searching up what went wrong did provide some challenges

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


Credits:
John Bryan Bendana
Replit Assistance