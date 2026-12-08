package main.java.year2026;

import java.io.File;
import java.util.List;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day8 {

    public static String nextString(String current, int size) {
        StringBuilder res = new StringBuilder();
        StringBuilder cutSection = new StringBuilder(current.substring(0, size)).reverse();
        res.append(current.substring(1)).append(cutSection);

        return res.toString();
    }

    public static String getPassword(String seed, int passwordStart, int passwordLength) {
        int currLen = seed.length();
        String curr = seed;

        String next = null;
        int i = 1;
        for (i = 1; i < 100; i++) {
            next = nextString(curr, i);
            // System.out.println(next);
            currLen += i;
            if (currLen >= passwordStart + passwordLength) {
                break;
            }
            curr = next;
        }

        int startIndex = passwordStart - i - 1;
        return next.substring(startIndex, startIndex+passwordLength);
    }

    public static long getTriangleIndex(long i, int seedLength) {
        if (i < seedLength) return i;
        long iteration = Math.floorDiv((long) Math.floor(1 + Math.sqrt(1 + 8*(i-seedLength))), 2);
        long triangleIndex = Math.floorDiv(iteration * (iteration + 3), 2);
        long fromIndex = seedLength - 2 - i + triangleIndex;
        return getTriangleIndex(fromIndex, seedLength);
    }
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day8.txt");
		List<String> puzzle = ReadFiles.readLineByLine(puzzleFile);

        String seed = puzzle.get(0).substring(6);
        int passwordStart = Integer.valueOf(puzzle.get(1).substring(16));
        int passwordLength = Integer.valueOf(puzzle.get(2).substring(17));

		Part1.part(seed, passwordStart, passwordLength);
		Part2.part(seed, passwordStart, passwordLength);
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
		public static void part(String seed, int passwordStart, int passwordLength) {

			System.out.println("Part 1: " + getPassword(seed, passwordStart, passwordLength));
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
		public static void part(String seed, int passwordStart, int passwordLength) {
            StringBuilder builder = new StringBuilder();
            long newPasswordStart = passwordStart + 100000000000000L;
            for (long n = 0; n < passwordLength; n++) {
                int i = (int) getTriangleIndex(newPasswordStart+n-1, seed.length());
                builder.append(seed.charAt(i));
            }
	
			System.out.println("Part 2: " + builder.toString());
		}
	}
}

