#include <stdio.h>
#include <string.h>
typedef struct
{
    int rank;       // Hand rank (1 = High Card, ..., 6 = Four of a Kind)
    int value;      // Value of the combination
    int highCard;   // Highest card in the hand
    int sorted[5];  // Cards sorted from highest to lowest for tie-breaking
} Hand;

/*
 * Convert a card character into its numeric value.
 */
int cardValue(char card)
{
    if (card >= '2' && card <= '9')
        return card - '0';

    if (card == 'T')
        return 10;
    if (card == 'J')
        return 11;
    if (card == 'Q')
        return 12;
    if (card == 'K')
        return 13;
    if (card == 'A')
        return 14;

    return 0;
}

/*
 * Count how many times each card appears.
 */
void countCards(char hand[], int count[])
{
    int i;

    // Initialize the array
    for (i = 0; i < 15; i++)
        count[i] = 0;

    // Count every card
    for (i = 0; i < 5; i++)
    {
        int value = cardValue(hand[i]);
        count[value]++;
    }
}

/*
 * Return the highest card in the hand.
 */
int getHighCard(int count[])
{
    int i;

    for (i = 14; i >= 2; i--)
    {
        if (count[i] > 0)
            return i;
    }

    return 0;
}

/*
 * Analyze the hand and determine its rank.
 */
Hand evaluateHand(int count[])
{
    Hand hand;

    hand.rank = 1;
    hand.value = 0;
    hand.highCard = getHighCard(count);

    int pair = 0;
    int numberOfPairs = 0;
    int three = 0;
    int four = 0;

    int i;
    int index = 0;

    for (i = 0; i < 5; i++)
        hand.sorted[i] = 0;

    // Search for pairs, triples and four of a kind
    for (i = 2; i <= 14; i++)
    {
        if (count[i] == 4)
            four = i;

        if (count[i] == 3)
            three = i;

        if (count[i] == 2)
        {
            pair = i;
            numberOfPairs++;
        }
    }

    // Assign the hand rank
    if (four)
    {
        hand.rank = 6;
        hand.value = four;
    }
    else if (three && numberOfPairs == 1)
    {
        hand.rank = 5; // Full House
        hand.value = three;
    }
    else if (three)
    {
        hand.rank = 4; // Three of a Kind
        hand.value = three;
    }
    else if (numberOfPairs == 2)
    {
        hand.rank = 3; // Two Pairs
        hand.value = pair;
    }
    else if (numberOfPairs == 1)
    {
        hand.rank = 2; // One Pair
        hand.value = pair;
    }
    else
    {
        hand.rank = 1; // High Card
        hand.value = hand.highCard;
    }

    for (i = 14; i >= 2; i--)
    {
        if (count[i] > 0)
        {
            int j;
            for (j = 0; j < count[i]; j++)
            {
                hand.sorted[index] = i;
                index++;
            }
        }
    }

    return hand;
}

/*
 * Compare two hands.
 * Return:
 *  1  -> first hand wins
 * -1  -> second hand wins
 *  0  -> tie
 */
int compareHands(Hand first, Hand second)
{
    if (first.rank > second.rank)
        return 1;

    if (first.rank < second.rank)
        return -1;

    if (first.value > second.value)
        return 1;

    if (first.value < second.value)
        return -1;

    for (int i = 0; i < 5; i++)
    {
        if (first.sorted[i] > second.sorted[i])
            return 1;

        if (first.sorted[i] < second.sorted[i])
            return -1;
    }

    return 0;
}

/*
 * Run all test cases.
 */
void runTests()
{
    char *hand1[] = {
        "KTQTT",
        "AKKAA",
        "A3A46",
        "A3A46",
        "TA982",
        "32233"
    };

    char *hand2[] = {
        "AAQQT",
        "222T2",
        "K32KT",
        "258AA",
        "98TA2",
        "A4A5A"
    };

    char *expected[] = {
        "First hand wins!",
        "Second hand wins!",
        "First hand wins!",
        "Second hand wins!",
        "It's a tie!",
        "First hand wins!"
    };

    int i;

    printf("Running tests...\n\n");

    for(i = 0; i < 6; i++)
    {
        int count1[15];
        int count2[15];

        countCards(hand1[i], count1);
        countCards(hand2[i], count2);

        Hand h1 = evaluateHand(count1);
        Hand h2 = evaluateHand(count2);

        int result = compareHands(h1, h2);

        printf("Test %d: %s vs %s\n", i + 1, hand1[i], hand2[i]);

        printf("Expected : %s\n", expected[i]);
        printf("Result   : ");

        if(result == 1)
            printf("First hand wins!");
        else if(result == -1)
            printf("Second hand wins!");
        else
            printf("It's a tie!");

        if ((result == 1 && strcmp(expected[i], "First hand wins!") == 0) ||
            (result == -1 && strcmp(expected[i], "Second hand wins!") == 0) ||
            (result == 0 && strcmp(expected[i], "It's a tie!") == 0))
        {
            printf("  [OK]");
        }
        else
        {
            printf("  [FAILED]");
        }

        printf("\n\n");
    }
}

int main(int argc, char *argv[])
{
    // If no arguments are given, run automatic tests
    if(argc == 1)
    {
        runTests();
        return 0;
    }

    // Check arguments
    if(argc != 3)
    {
        printf("Usage: %s HAND1 HAND2\n", argv[0]);
        return 1;
    }

    int count1[15];
    int count2[15];

    countCards(argv[1], count1);
    countCards(argv[2], count2);

    Hand hand1 = evaluateHand(count1);
    Hand hand2 = evaluateHand(count2);

    int result = compareHands(hand1, hand2);

    if(result == 1)
        printf("First hand wins!\n");
    else if(result == -1)
        printf("Second hand wins!\n");
    else
        printf("It's a tie!\n");

    return 0;
}