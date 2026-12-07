////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief aoc.solver tests
////////////////////////////////////////////////////////////////////////////////////////////////////
#include <CppUTest/TestHarness.h>

import std;
import aoc;

using namespace AoC::Solver;

TEST_GROUP(SolverTests)
{
};

TEST(SolverTests, UniqueSolutionWithMultipleRightHandSides)
{
    // x + y = 3, x - y = 1  and  x + y = 5, x - y = -1
    auto const system = solve_linear_system({ { 1, 1, 3, 5 }, { 1, -1, 1, -1 } }, 2);
    CHECK_TRUE(system.has_value());
    CHECK_EQUAL(2u, system->rank());

    auto const x = system->value(0);
    auto const y = system->value(1);
    CHECK_TRUE(x.has_value() && y.has_value());
    DOUBLES_EQUAL(2.0, (*x)[0], 1e-9);
    DOUBLES_EQUAL(2.0, (*x)[1], 1e-9);
    DOUBLES_EQUAL(1.0, (*y)[0], 1e-9);
    DOUBLES_EQUAL(3.0, (*y)[1], 1e-9);
}

TEST(SolverTests, UnderdeterminedSystemStillDeterminesSomeVariables)
{
    // a = 4, b - c = 1: a is determined, b and c are not
    auto const system = solve_linear_system({ { 1, 0, 0, 4 }, { 0, 1, -1, 1 } }, 3);
    CHECK_TRUE(system.has_value());
    CHECK_TRUE(system->is_determined(0));
    CHECK_FALSE(system->is_determined(1));
    CHECK_FALSE(system->is_determined(2));
    DOUBLES_EQUAL(4.0, (*system->value(0))[0], 1e-9);
}

TEST(SolverTests, VariableRecoveredBySolvingAcrossSeveralEquations)
{
    // Single-unknown propagation stalls here: every equation has two unknowns.
    // a + b = 10, a - b = 2, c = a + b
    auto const system = solve_linear_system({ { 1, 1, 0, 10 }, { 1, -1, 0, 2 }, { 1, 1, -1, 0 } }, 3);
    CHECK_TRUE(system.has_value());
    DOUBLES_EQUAL(6.0, (*system->value(0))[0], 1e-9);
    DOUBLES_EQUAL(4.0, (*system->value(1))[0], 1e-9);
    DOUBLES_EQUAL(10.0, (*system->value(2))[0], 1e-9);
}

TEST(SolverTests, InconsistentOrMalformedSystemsAreRejected)
{
    CHECK_FALSE(solve_linear_system({ { 1, 1, 2 }, { 1, 1, 3 } }, 2).has_value());
    CHECK_FALSE(solve_linear_system({ { 1, 1, 2 }, { 1, 1 } }, 2).has_value());
    CHECK_FALSE(solve_linear_system({}, 2).has_value());
}
