package main.java.year2026;

import java.io.File;
import java.util.Comparator;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.IntStream;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day3 {
    private record Point(int r, int c) {}

    private record Square(List<Point> points) {
        Square {
            points = points.stream()
            .sorted(Comparator.comparingInt(Point::r)
                .thenComparingInt(Point::c))
            .toList();
        }
    }

    private static class TreeMap {
        int nRows, nCols;
        Set<Point> grid;

        public TreeMap(List<List<String>> grid, String tree) {
            List<Point> trees = IntStream.range(0, grid.size())
                .boxed()
                .flatMap(r -> IntStream.range(0, grid.get(r).size())
                    .filter(c -> grid.get(r).get(c).equals(tree))
                    .mapToObj(c -> new Point(r, c))
                ).toList();
            this.grid = new HashSet<>(trees);
            this.nRows = grid.size();
            this.nCols = grid.get(0).size();
        }

        public Set<Point> getTrees() {
            return grid;
        }

        public int countSquares(Point p) {
            int r = p.r(), c = p.c();
            int squareCount = 0;
            for (int d = 1; r+d < nRows && c+d < nCols; d++) {
                Point opposite = new Point(r+d, c+d);
                if (grid.contains(opposite) && checkIntermediateCorners(p, opposite)) {
                    squareCount++;
                }
            }
            return squareCount;
        }

        private boolean checkIntermediateCorners(Point currP, Point oppP) {
            Point intermediateA = new Point(currP.r(), oppP.c());
            Point intermediateB = new Point(oppP.r(), currP.c());

            if (grid.contains(intermediateA) && grid.contains(intermediateB)) return true;
            return false;
        }

        public int countSquaresWithRotation(Point p) {
            int r = p.r(), c = p.c();
            Set<Square> squares = new HashSet<>();
            for (Point o: grid) {
                if (p.equals(o)) continue;
                int dr = o.r() - r;
                int dc = o.c() - c;

                int rr = -dc, rc = dr;
                Point pointA = new Point(r + rr, c + rc),
                    pointB = new Point(o.r() + rr, o.c() + rc);
                
                if (grid.contains(pointA) && grid.contains(pointB)) squares.add(new Square(List.of(p, o, pointA, pointB)));
            }
            return squares.size();
        }
    }
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day3.txt");
		List<List<String>> puzzle = ReadFiles.readIntoMatrix(puzzleFile);
        TreeMap trees = new TreeMap(puzzle, "#");

		Part1.part(trees);
		Part2.part(trees);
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
		public static void part(TreeMap treeMap) {
            Set<Point> trees = treeMap.getTrees();
            int squares = 0;
            for (Point p: trees) {
                squares += treeMap.countSquares(p);
            }

			System.out.println("Part 1: " + squares);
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
		public static void part(TreeMap treeMap) {
            Set<Point> trees = treeMap.getTrees();
            int squares = 0;
            for (Point p: trees) {
                squares += treeMap.countSquaresWithRotation(p);
            }

			System.out.println("Part 2: " + Math.floorDiv(squares, 4));
		}
	}
}

