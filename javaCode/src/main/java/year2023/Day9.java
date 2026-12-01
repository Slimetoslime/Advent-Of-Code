package main.java.year2023;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day9 {
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2023/Day9.txt");
		List<String> puzzle = ReadFiles.readLineByLine(puzzleFile);
		Part1.part(puzzle);
		Part2.part(puzzle);
	}
	
	private static int nextItem(List<Integer> sequence) {
		boolean allEqual = sequence.stream().distinct().limit(2).count() <= 1;
		if (allEqual) return sequence.get(0);
		
		List<Integer> subseries = new ArrayList<>();
		for (int i = 0; i < sequence.size()-1; i++) {
			int difference = sequence.get(i+1) - sequence.get(i);
			subseries.add(difference);
		}
		
		return sequence.getLast() + nextItem(subseries);
	}
	
	private static int previousItem(List<Integer> sequence) {
		boolean allEqual = sequence.stream().distinct().limit(2).count() <= 1;
		if (allEqual) return sequence.get(0);
		
		List<Integer> subseries = new ArrayList<>();
		for (int i = 0; i < sequence.size()-1; i++) {
			int difference = sequence.get(i+1) - sequence.get(i);
			subseries.add(difference);
		}
		
		return sequence.getFirst() - previousItem(subseries);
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
		public static void part(List<String> histories) {
			int total = 0;
			
			for (String history: histories) {
				String[] entries = history.split(" ");
				List<Integer> intEntries = Arrays.asList(entries).stream().map(Integer::valueOf).toList();
				
				total += nextItem(intEntries);
			}

			System.out.println("Part 1: " + total);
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
		public static void part(List<String> histories) {
			int total = 0;
			
			for (String history: histories) {
				String[] entries = history.split(" ");
				List<Integer> intEntries = Arrays.asList(entries).stream().map(Integer::valueOf).toList();
				
				total += previousItem(intEntries);
			}
	
			System.out.println("Part 2: " + total);
		}
	}
}

