# Team guide

## How to run
1. Compile: `g++ restaurant.cpp -o restaurant` (Windows: `g++ restaurant.cpp -o restaurant.exe`; in Dev-C++ press Compile)
2. Start: `python server.py` (Linux may need `python3`)
3. Open http://localhost:8000
Reset customer numbers before a demo: delete counter.txt and queue.txt.

## The story (everyone learns this)
Website writes input.txt -> C++ reads it -> C++ writes output.txt -> website shows it.
The program runs once per click and then ends, so it remembers things in files.

## Files
| File | Holds |
|---|---|
| menu.txt | code, name, price, cooking seconds |
| input.txt | ORDER, name, number of lines, then "code quantity"; or just SERVE |
| output.txt | the result |
| queue.txt | waiting orders: customer number, seconds |
| counter.txt | last customer number |

Rule: dish codes in menu.txt must stay 1, 2, 3... in order with positive price and time.

## Member 1: loadMenu
Say: "I open menu.txt and copy each dish into arrays. Names go in a 1D array, price and time in a 2D array."
- Why two arrays? One array holds one data type: text in one, numbers in the other.
- What stops the loop? End of file, or 20 dishes.
- What does it return? The number of dishes.

## Member 2: takeOrder
Say: "I read the order and reject wrong dish codes or quantities."
- Why check if the website already limits input? input.txt can be edited by hand.
- What does 0 mean? Invalid order.
- What is order[i][0] and order[i][1]? Code and quantity.

## Member 3: cookingTime, serveNextOrder
Say: "I add up cooking time, and I serve the oldest order first."
- Why code - 1? Arrays start at index 0.
- What is first come, first served called? FIFO, a queue.
- How is an order removed? Rewrite the file starting from index 1.

## Member 4: addToQueue
Say: "I give the customer an ID, add the order to the kitchen queue and work out the waiting time."
- Why counter.txt? Variables are lost when the program ends.
- What is ios::app? Add to the end without erasing.
- How is waiting time found? All queued seconds plus this order.

## Member 5: generateBill
Say: "I calculate subtotal, discount and tax, then write the bill."
- When is there a discount? Subtotal 2000 or more: 10%.
- Tax is on which amount? After discount.
- Why integers? Whole rupees; the fraction is dropped.

## Leader: main (and everything else)
- Why does takeOrder have `ifstream &input`? A file stream must be passed by reference; it continues reading where main stopped.
- Why is waitTime an array of size 1? A function returns one value; arrays let it hand back a second one.
- Why can functions change arrays? The function receives the original array, not a copy.
- Why `names[]` but `menu[][2]`? A 2D array parameter needs its column size.
- Limitations (say them yourself): one-word names (spaces become _), one kitchen, the countdown is only visual, served time is not subtracted until Serve is pressed.

## Practice that works
Each member explains their function aloud without notes, then changes one thing
(discount to 15%, maximum quantity to 5, add a dish in menu.txt) and runs it.
