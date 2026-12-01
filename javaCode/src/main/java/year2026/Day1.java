package main.java.year2026;

import java.io.File;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day1 {
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day1.txt");
		List<Integer> puzzle = ReadFiles.readLineByLine(puzzleFile).stream().map(Integer::valueOf).toList();

		Part1.part(puzzle);
		Part2.part(puzzle);
	}

	public static Map<Integer, Integer> countMap(List<Integer> nums) {
		Map<Integer, Integer> res = new HashMap<>();

		for (int n: nums) {
			res.putIfAbsent(n, 0);
			res.computeIfPresent(n, (_, v) -> v+1);
		}

		return res;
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
		public static void part(List<Integer> puzzle) {
			Map<Integer, Integer> mapCount = countMap(puzzle);
			Integer res = mapCount.entrySet()
				.stream()
				.sorted(Collections.reverseOrder(Map.Entry.comparingByValue()))
				.limit(3).map(Map.Entry::getKey)
				.reduce(1, (a, b) -> a*b);

			System.out.println("Part 1: " + res);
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
		public static void part(List<Integer> puzzle) {
			Map<Integer, Integer> mapCount = countMap(puzzle);
			Integer res = mapCount.entrySet()
				.stream()
				.sorted(Map.Entry.comparingByValue())
				.limit(3).map(Map.Entry::getKey)
				.reduce(1, (a, b) -> a*b);
	
			System.out.println("Part 2: " + res);
		}
	}
}

