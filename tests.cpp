#define UNIT_TEST
#include "snake_gamebox.cpp"

#include <iostream>
#include <vector>
#include <cassert>

// ============================================================================
// Test Double: StubInput (Passed through the InputSource Seam)
// Gerard Meszaros category: Stub / Fake providing predetermined query values
// ============================================================================
class StubInput : public InputSource {
private:
    std::vector<char> sequence;
    size_t index;

public:
    StubInput(const std::vector<char> &keys = {}) : sequence(keys), index(0) {}

    void queueKey(char c) {
        sequence.push_back(c);
    }

    void queueKeys(const std::vector<char> &keys) {
        sequence.insert(sequence.end(), keys.begin(), keys.end());
    }

    bool hasInput() override {
        return index < sequence.size();
    }

    char readChar() override {
        if (index < sequence.size()) {
            return sequence[index++];
        }
        return '\0';
    }

    void reset() {
        sequence.clear();
        index = 0;
    }
};

// ============================================================================
// Part B Baseline Test: Rule 1 (Obstacle Collision)
// ============================================================================
void test_obstacle_collision() {
    std::vector<Point> blocks = {{5, 5}, {10, 12}, {15, 20}};

    // Head directly matches a block -> must return true
    assert(hitBlock(blocks, {5, 5}) == true);
    assert(hitBlock(blocks, {10, 12}) == true);
    assert(hitBlock(blocks, {15, 20}) == true);

    // Head on empty cell -> safe transit
    assert(hitBlock(blocks, {0, 0}) == false);
    assert(hitBlock(blocks, {5, 6}) == false);
    std::cout << "[PASS] Obstacle collision (hitBlock) verified." << std::endl;
}

// ============================================================================
// Part D & E Tests: Rule 5 (Direction Change & Reverse Prevention)
// Smells present (for Part F evaluation):
// 1. Eager Test: exercises 90-deg turns, 180-deg rejections, and speed in one act
// 2. Assertion Roulette: sequence of bare asserts on positional values
// ============================================================================
void test_direction_changes() {
    // Shared state variables
    char dir = 'd';
    int speed = 5;
    bool rainbow = false;
    bool paused = false;
    bool playAgain = true;
    bool gameOver = false;

    // --- Smell 1 (Eager Test): Valid turns, reverse rejections & controls all in one ---
    
    // Valid 90-degree turn: East ('d') -> North ('w')
    StubInput inputW({'w'});
    processInput(inputW, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'w'); // Smell 2: Assertion Roulette (bare assert without message)

    // Invalid 180-degree reversal: North ('w') cannot reverse to South ('s')
    StubInput inputS({'s'});
    processInput(inputS, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'w'); // Must remain North ('w')

    // Valid 90-degree turn: North ('w') -> West ('a')
    StubInput inputA({'a'});
    processInput(inputA, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'a');

    // Invalid 180-degree reversal: West ('a') cannot reverse to East ('d')
    StubInput inputD({'d'});
    processInput(inputD, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'a'); // Must remain West ('a')

    // Valid 90-degree turn: West ('a') -> South ('s')
    StubInput inputS2({'s'});
    processInput(inputS2, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 's');

    // Invalid 180-degree reversal: South ('s') cannot reverse to North ('w')
    StubInput inputW2({'w'});
    processInput(inputW2, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 's'); // Must remain South ('s')

    // Case-insensitivity check: uppercase 'D' turns South ('s') -> East ('d')
    StubInput inputUpperD({'D'});
    processInput(inputUpperD, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'd');

    // Control key check inside same function (Eager Test smell): speed increment
    StubInput inputPlus({'+'});
    processInput(inputPlus, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(speed == 6);

    // Empty input check: should not mutate state
    StubInput emptyInput;
    processInput(emptyInput, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'd');
    assert(speed == 6);

    std::cout << "[PASS] Direction changes & reverse rejection verified." << std::endl;
}

// Arrow keys navigation test (Windows scan code simulation: -32 then keycode)
void test_arrow_keys_navigation() {
    char dir = 'd';
    int speed = 5;
    bool rainbow = false;
    bool paused = false;
    bool playAgain = true;
    bool gameOver = false;

    // Up arrow (72): turn North
    StubInput inputUp({(char)-32, 72});
    processInput(inputUp, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'w');

    // Left arrow (75): turn West
    StubInput inputLeft({(char)-32, 75});
    processInput(inputLeft, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'a');

    // Down arrow (80): turn South
    StubInput inputDown({(char)-32, 80});
    processInput(inputDown, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 's');

    // Right arrow (77): turn East
    StubInput inputRight({(char)-32, 77});
    processInput(inputRight, dir, speed, rainbow, paused, playAgain, gameOver);
    assert(dir == 'd');

    std::cout << "[PASS] Arrow keys navigation verified." << std::endl;
}

int main() {
    std::cout << "=== Running Snake Game Lab 4 Test Suite ===" << std::endl;
    test_obstacle_collision();
    test_direction_changes();
    test_arrow_keys_navigation();
    std::cout << "=== All tests passed successfully! ===" << std::endl;
    return 0;
}
