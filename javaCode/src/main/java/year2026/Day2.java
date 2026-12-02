package main.java.year2026;

import java.io.File;
import java.util.Arrays;
import java.util.Comparator;
import java.util.stream.Collectors;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day2 {

    private static class Program {
        int n;
        String waypoints;
        int currIndex;

        public Program() {
            this(0);
        }

        public Program(int start) {
            this("roygbv", start);
        }

        public Program(String waypoints, int start) {
            this.n = waypoints.length();
            this.waypoints = waypoints;
            this.currIndex = start;
        }

        /** Steps forward to the next specified character
         * 
         * @param nextWaypoint Character of the next waypoint
         * @return Integer number of steps took to reach the next waypoint.
         */
        public int stepTo(char nextWaypoint) {
            int nextIndex = waypoints.indexOf(nextWaypoint);
            if (currIndex == nextIndex) return n;
            else {
                int steps;
                if (currIndex < nextIndex) steps = nextIndex - currIndex;
                else steps = n + nextIndex - currIndex;
                currIndex = nextIndex;
                return steps;
            }
        }
    }

    static class OptimalSort implements Comparator<Character> {
        String naturalOrder = "rvbgyo";

        @Override 
        public int compare(Character x, Character y) {
            Integer xIndex = naturalOrder.indexOf(x);
            Integer yIndex = naturalOrder.indexOf(y);
            return xIndex.compareTo(yIndex);
        }
    }
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day2.txt");
		String puzzle = ReadFiles.readFileRaw(puzzleFile).strip();
		Part1.part(puzzle);
		Part2.part(puzzle);
	}

    private static int countSteps(String waypoints) {
        Program robot = new Program();

        int totalSteps = 0;
        for (char c: waypoints.toCharArray()) {
            int steps = robot.stepTo(c);
            totalSteps += steps;
        }

        return totalSteps;
    }
	
	/**
 	* =========================================================================
 	* START OF PART 1
 	* =========================================================================
 	*/

	class Part1 {

		/**
		 * Solves the first part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part(String waypoints) {

			System.out.println("Part 1: " + countSteps(waypoints));
		}
	}
	
	/**
	 * =========================================================================
	 * START OF PART 2
	 * =========================================================================
	 */

	class Part2 {

		/**
		 * Solves the second part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part(String waypoints) {
            Character[] optimalCharArr = 
                waypoints.chars()
                .mapToObj(c -> (char) c)
                .toArray(Character[]::new);
            Arrays.sort(optimalCharArr, new OptimalSort());
            String optimalWaypoints = new String(
                Arrays.stream(optimalCharArr)
                .map(String::valueOf)
                .collect(Collectors.joining())
            );
	
			System.out.println("Part 2: " + countSteps(optimalWaypoints));
		}
	}
}

