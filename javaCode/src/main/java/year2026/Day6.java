package main.java.year2026;

import java.io.File;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Queue;
import java.util.Set;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day6 {

    private static int gridSize;
    private static Map<Integer, Set<Integer>> adjacencyList = new HashMap<>();
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day6.txt");
		List<String> puzzle = ReadFiles.readLineByLine(puzzleFile);
        populateAdjacencyList(puzzle);
        gridSize = (int) Math.sqrt(adjacencyList.size());

		Part1.part();
		Part2.part();
	}

    private static void populateAdjacencyList(List<String> puzzle) {
        for (String line: puzzle) {
            String[] splitLine = line.split("-");
            int source = Integer.valueOf(splitLine[0]);
            adjacencyList.putIfAbsent(source, new HashSet<>());
            for (String targetStr: splitLine[1].split(",")) {
                int target = Integer.valueOf(targetStr);
                adjacencyList.putIfAbsent(target, new HashSet<>());

                adjacencyList.get(source).add(target);
                adjacencyList.get(target).add(source);
            }
        }
    }

    private static record Node(int current, int steps) {}
    private static boolean checkEqualDistance(int start) {
        Set<Integer> visited = new HashSet<>();
        Queue<Node> toVisit = new ArrayDeque<>();

        toVisit.add(new Node(start, 0));
        visited.add(start);

        int edgeDistance = -1;
        int edgesFound = 0;

        while (!toVisit.isEmpty()) {
            Node current = toVisit.poll();

            Set<Integer> neighbours = adjacencyList.get(current.current());

            // Check whether this node is on an edge
            if (neighbours.size() < 4) {

                if (edgeDistance == -1) {
                    edgeDistance = current.steps();
                } else if (current.steps() != edgeDistance) {
                    return false;
                }

                edgesFound++;

                if (edgesFound == 4) {
                    return true;
                }
            }

            for (int next: neighbours) {
                if (visited.add(next)) {
                    toVisit.add(new Node(next, current.steps() + 1));
                }
            }
        }

        return false;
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
		public static void part() {
            List<Integer> innerNodes = adjacencyList.keySet().stream().filter(x -> adjacencyList.get(x).size() == 4).toList();
            for (int x: innerNodes) {
                if (checkEqualDistance(x)) {
                    System.out.println("Part 1: " + x);
                    return;
                }
            }
			System.out.println("Nothing was found?");
		}
	}

    private static record Point(int x, int y) {}
    private static record Reference (Point point, Map<Integer, Integer> distances) {}

    private static Map<Integer, Integer> calculateDistanceMap(int start) {
        Map<Integer, Integer> result = new HashMap<>();
        Queue<Node> toVisit = new ArrayDeque<>();

        toVisit.add(new Node(start, 0));
        result.put(start, 0);

        while (!toVisit.isEmpty()) {
            Node current = toVisit.poll();

            for (int next : adjacencyList.get(current.current())) {
                if (result.containsKey(next)) continue;

                int distance = current.steps() + 1;

                result.put(next, distance);
                toVisit.add(new Node(next, distance));
            }
        }

        return result;
    }

    private static Set<Point> triangulate(int node, Map<Integer, Reference> references) {
        Set<Point> coords = null;
        for (Reference ref: references.values()) {
            Point p = ref.point();
            Map<Integer, Integer> dists = ref.distances();

            int dist = dists.get(node);
            int x = p.x(), y = p.y();

            Set<Point> candidates = new HashSet<>();
            for (int dx = 0; dx <= dist; dx++) {
                int dy = dist - dx;

                candidates.add(new Point(x+dx, y+dy));
                candidates.add(new Point(x+dx, y-dy));
                candidates.add(new Point(x-dx, y+dy));
                candidates.add(new Point(x-dx, y-dy));
            }

            if (coords == null) coords = candidates;
            else coords.retainAll(candidates);
        }

        return coords == null ? new HashSet<>() : coords;
    }
	
	/**
	 * =========================================================================
	 * START OF PART 2
	 * =========================================================================
	 */

    // I couldn't figure this out. Thanks to u/BoringEntropist!
	class Part2 {

		/**
		 * Solves the second part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part() {
            Map<Integer, Point> initialRefs = Map.of(
                1, new Point(47, 30),
                2, new Point(29, 59),
                3, new Point(56, 35)
            );

            Map<Integer, Reference> references = new HashMap<>();
            for (var entry: initialRefs.entrySet()) {
                int node = entry.getKey();

                references.put(node, new Reference(entry.getValue(), calculateDistanceMap(node)));
            }

            while (true) {
                Set<Point> coords = triangulate(2026, references);
                if (coords.size() == 1) {
                    Point res = coords.iterator().next();
                    System.out.println("Part 2: " + res.x() + "," + res.y());
                    return;
                }

                boolean foundNewReference = false;
                for (int node: adjacencyList.keySet()) {
                    if (references.containsKey(node)) continue;
                    coords = triangulate(node, references);
                    if (coords.size() == 1) {
                        Point p = coords.iterator().next();
                        references.put(node, new Reference(p, calculateDistanceMap(node)));

                        foundNewReference = true;
                        break;
                    }
                }

                if (!foundNewReference) throw new IllegalStateException("You weren't supposed to see this!");
            }
		}
	}
}

