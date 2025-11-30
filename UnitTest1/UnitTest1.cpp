#include "pch.h"
#include "CppUnitTest.h"
#include "../psd13/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
        TEST_METHOD(TestGreedyColoring)
        {
            int n = 4;

            int** g = new int* [n];
            for (int i = 0; i < n; i++)
                g[i] = new int[n];

            int data[4][4] =
            {
                {0,1,0,1},
                {1,0,1,0},
                {0,1,0,1},
                {1,0,1,0}
            };

            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    g[i][j] = data[i][j];

            int* color = new int[n];
            for (int i = 0; i < n; i++) color[i] = 0;

            greedyColoring(g, n, color);

            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (g[i][j] == 1)
                    {
                        Assert::IsTrue(color[i] != color[j],
                            L"Adjacent vertices must have different colors");
                    }
                }
            }

            int maxColor = getMaxColor(color, n);
            Assert::AreEqual(2, maxColor);
        }

	};
}
