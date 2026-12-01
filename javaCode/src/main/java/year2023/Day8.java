package main.java.year2023;

import java.io.File;
import java.util.Arrays;
import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.Queue;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day8 {
	
	private static Map<String, String[]> binMap = new HashMap<>();
	public static void main(String[] args) {
		File puzzleFile = new File("input/2023/Day8.txt");
		List<String> puzzle = ReadFiles.readDoubleGap(puzzleFile);
		
		String instructions = puzzle.get(0);
		String[] mapList = puzzle.get(1).split("\r\n");

		Queue<String> startPoints = dataStructureParsing(mapList);
		
		Part1.part(instructions);
		Part2.part(instructions, startPoints);
	}
	
	/** Parses inputs to relevant data structures.
	 * 
	 * @param mapList Relations between the variables in String from.
	 * @return a LinkedList containing the multiple start points ending with 'A' for Part 2.
	 */
	private static Queue<String> dataStructureParsing(String[] mapList) {
		Queue<String> startPoints = new LinkedList<>();
		Pattern pattern = Pattern.compile("(.*) = \\((.*), (.*)\\)");
		
		for (int i = 0; i < mapList.length; i++) {
			Matcher matcher = pattern.matcher(mapList[i]);
			matcher.matches();
			
			String from = matcher.group(1);
			String[] to = new String[] {matcher.group(2), matcher.group(3)};
			
			binMap.put(from, to);
			if (from.charAt(2) == 'A') startPoints.add(from);
		}
		
		return startPoints;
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
		public static void part(String instructions) {
			int steps = 0;
			int insLength = instructions.length();
			String current = "AAA";
			
			while (!current.equals("ZZZ")) {
				int currentIns = steps % insLength;
				char ins = instructions.charAt(currentIns);
				String[] options = binMap.get(current);
				
				if (ins == 'R') current = options[1];
				else current = options[0];
				
				steps++;
			}

			System.out.println("Part 1: " + steps);
		}
	}
	
	/**
	 * =========================================================================
	 * START OF PART 2
	 * =========================================================================
	 */

	class Part2 {
		
		static long lcm(List<Long> numbers) {
	        return numbers.stream().reduce(
	            1L, (x, y) -> (x * y) / gcd(x, y));
	    }

	    static long gcd(long a, long b) {
	        if (b == 0)
	            return a;
	        return gcd(b, a % b);
	    }

		/**
		 * Solves the second part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part(String instructions, Queue<String> startPoints) {
			int steps = 0;
			int insLength = instructions.length();
			int pointsSize = startPoints.size();
			
			int pointsFinished = 0;
			String[] endPoints = new String[startPoints.size()];
			int[] cycleLength = new int[startPoints.size()];
			Arrays.fill(cycleLength, 0);
			
			// Keep track of the calculated cycles
			while (pointsFinished < pointsSize) {
				int currentIns = steps % insLength;
				char ins = instructions.charAt(currentIns);
				
				for (int i = 0; i < pointsSize; i++) {
					String current = startPoints.poll();
					String[] options = binMap.get(current);
					
					if (ins == 'R') current = options[1];
					else current = options[0];
					
					// If the last character is a 'Z'...
					if (current.charAt(2) == 'Z') {
						if (endPoints[i] == null) { // If it is the first time we saw this, ...
							endPoints[i] = current; // ... update the loop anchor.
						} else if (current.equals(endPoints[i])) { // If it is the second time we saw this, ...
							endPoints[i] = "Finished"; // ... then set it to be 'Finished' and stop totalling
							pointsFinished++; // Mark it as finished.
						}
					}
					
					// Count the number of steps in the loop.
					if (endPoints[i] != null && !endPoints[i].equals("Finished")) {
						cycleLength[i]++;
					}
					
					startPoints.add(current);
				}
				
				steps++;
			}
	
			List<Integer> cycles = Arrays.stream(cycleLength).boxed().toList();
			List<Long> longCycles = cycles.stream().map(Long::valueOf).toList();
			System.out.println("Part 2: " + lcm(longCycles)); // Calculate the LCM to find where everything intersects.
		}
	}
}

