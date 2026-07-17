# poker_test

The task is to implement an algorithm to rank two poker hands, which one wins. In the test, you get following for example following hands:

KQ23Q and TA3J7, where A = Ace, K = King, Q = Queen, J = Jack, T = Ten and 1…9 is according number.

So the algorithm should be able to say that the firsthand wins (two queens vs. ace as high card).

Program should be written in c thus should be run as following:

- gcc -o poker poker.c
- ./poker KQ23Q TA3J7 => First hand wins!
- ./poker => run automatic tests
