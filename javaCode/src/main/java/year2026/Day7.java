package main.java.year2026;

import java.io.File;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Iterator;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Map.Entry;
import java.util.Queue;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day7 {

    private static interface Instruction {
        public void updateLocation(Location loc);
    }

    private static Map<String, Location> positionsMap = new HashMap<>();
    private static Map<String, List<Instruction>> instructions = new HashMap<>();

    private static record AtLocation(int x, int y) implements Instruction {
        @Override
        public void updateLocation(Location loc) {
            // System.out.println("Set location " + loc.getNode());
            loc.setXY(x, y);
        }
    }
    private static record offsetLocation(String fromNode, int dx, int dy) implements Instruction {
        @Override
        public void updateLocation(Location loc) {
            // System.out.println("Offset location " + loc.getNode() + " from " + fromNode + " by (" + dx + ", " + dy + ")");
            Location fromLocation = positionsMap.get(fromNode);
            loc.setXY(fromLocation.getX() + dx, fromLocation.getY() + dy);
        }
    }
    private static record halfwayLocation(String pointA, String pointB) implements Instruction {
        @Override
        public void updateLocation(Location loc) {
            // System.out.println("Set location " + loc.getNode() + " halfway between " + pointA + " and " + pointB);
            Location posA = positionsMap.get(pointA), posB = positionsMap.get(pointB);
            loc.setX((posA.getX() + posB.getX()) / 2);
            loc.setY((posA.getY() + posB.getY()) / 2);
        }
    }

    // key is a value that depends on the value set.
    private static Map<String, Set<String>> dependencyMap = new HashMap<>();

    private static class Location {
        String node;
        Integer x, y;

        public Location(String node) {
            this(node, null, null);
        }

        public Location(String node, Integer x, Integer y) {
            this.node = node;
            setXY(x, y);
        }

        public String getNode() {
            return node;
        }

        public Integer getX() {
            return x;
        }

        public Integer getY() {
            return y;
        }

        public void setXY(Integer x, Integer y) {
            setX(x);
            setY(y);
        }

        public void setX(Integer x) {
            this.x = x;
        }

        public void setY(Integer y) {
            this.y = y;
        }

        @Override
        public int hashCode() {
            final int prime = 31;
            int result = 1;
            result = prime * result + ((node == null) ? 0 : node.hashCode());
            result = prime * result + ((x == null) ? 0 : x.hashCode());
            result = prime * result + ((y == null) ? 0 : y.hashCode());
            return result;
        }

        @Override
        public boolean equals(Object obj) {
            if (this == obj)
                return true;
            if (obj == null)
                return false;
            if (getClass() != obj.getClass())
                return false;
            Location other = (Location) obj;
            if (node == null) {
                if (other.node != null)
                    return false;
            } else if (!node.equals(other.node))
                return false;
            if (x == null) {
                if (other.x != null)
                    return false;
            } else if (!x.equals(other.x))
                return false;
            if (y == null) {
                if (other.y != null)
                    return false;
            } else if (!y.equals(other.y))
                return false;
            return true;
        }

        @Override
        public String toString() {
            return "Location [node=" + node + ", x=" + x + ", y=" + y + "]";
        }

    };

    private static List<String> topologicalSort() {
        List<String> sorted = new ArrayList<>();

        Queue<String> toProcess = new ArrayDeque<>();
        Set<String> incomings = new HashSet<>(dependencyMap.values().stream().flatMap(Set::stream).toList());
        incomings.removeAll(dependencyMap.keySet());
        toProcess.addAll(incomings);

        Map<String, Set<String>> mapCopy = new HashMap<>();
        dependencyMap.forEach((k, v) -> mapCopy.put(k, new HashSet<>(v)));
        while (!toProcess.isEmpty()) {
            String popped = toProcess.poll();
            sorted.add(popped);

            Iterator<Entry<String, Set<String>>> iterator = mapCopy.entrySet().iterator();

            while (iterator.hasNext()) {
                Entry<String, Set<String>> entry = iterator.next();
                if (entry.getValue().contains(popped)) {
                    entry.getValue().remove(popped);
                    if (entry.getValue().isEmpty()) {
                        toProcess.add(entry.getKey());
                        iterator.remove();
                    }
                }
            }
        }

        if (!mapCopy.isEmpty()) throw new IllegalStateException("Cycle detected!");
        return sorted;
    }

    private static void populateDependencyMap(List<String> positionLines) {
        Pattern atPattern = Pattern.compile("(\\w+) is at (\\d+),(\\d+)");
        Pattern betweenPattern = Pattern.compile("(\\w+) is between (\\w+) and (\\w+)");
        Pattern offsetPattern = Pattern.compile("(\\w+) is ((?:\\+|\\-)\\d+),((?:\\+|\\-)\\d+) from (\\w+)");

        for (String line: positionLines) {
            Matcher atMatcher = atPattern.matcher(line);
            if (atMatcher.find()) {
                Location loc = new Location(atMatcher.group(1));
                positionsMap.put(loc.getNode(), loc);
                Instruction ins = new AtLocation(
                    Integer.valueOf(atMatcher.group(2)), 
                    Integer.valueOf(atMatcher.group(3))
                );
                instructions.computeIfAbsent(loc.getNode(), k -> new ArrayList<>()).add(ins);
                continue;
            }
            Matcher betweenMatcher = betweenPattern.matcher(line);
            if (betweenMatcher.find()) {
                Location loc = new Location(betweenMatcher.group(1));
                positionsMap.put(loc.getNode(), loc);
                Instruction ins = new halfwayLocation(betweenMatcher.group(2), betweenMatcher.group(3));
                instructions.computeIfAbsent(loc.getNode(), k -> new ArrayList<>()).add(ins);

                dependencyMap.putIfAbsent(loc.getNode(), new HashSet<>());
                dependencyMap.get(loc.getNode()).add(betweenMatcher.group(2));
                dependencyMap.get(loc.getNode()).add(betweenMatcher.group(3));
                continue;
            }
            Matcher offsMatcher = offsetPattern.matcher(line);
            if (offsMatcher.find()) {
                Location loc = new Location(offsMatcher.group(1));
                positionsMap.put(loc.getNode(), loc);
                Instruction ins = new offsetLocation(
                    offsMatcher.group(4), 
                    Integer.valueOf(offsMatcher.group(2)), 
                    Integer.valueOf(offsMatcher.group(3))
                );
                instructions.computeIfAbsent(loc.getNode(), k -> new ArrayList<>()).add(ins);
                dependencyMap.putIfAbsent(loc.getNode(), new HashSet<>());
                dependencyMap.get(loc.getNode()).add(offsMatcher.group(4));
                continue;
            }
        }
    } 
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day7.txt");
		List<String> puzzle = ReadFiles.readLineByLine(puzzleFile);
        populateDependencyMap(puzzle);

		Part1.part();
		Part2.part();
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
            List<String> sorted = topologicalSort();
            for (String nodeStr: sorted) {
                Location loc = positionsMap.get(nodeStr);
                List<Instruction> insSet = instructions.get(nodeStr);

                try {
                    for (Instruction ins: insSet) ins.updateLocation(loc);
                } catch (Exception e) {
                    continue;
                }
            }

            Location shovel = positionsMap.get("SHOVEL");
			System.out.println("Part 1: " + shovel.getX() + "," + shovel.getY());
		}
	}
	
	/**
	 * =========================================================================
	 * START OF PART 2
	 * =========================================================================
	 */

    private static class Equation {
        private final Map<Integer, Double> coefficients;
        private final double rhs;

        public Equation(Map<Integer, Double> coefficients, double rhs) {
            this.coefficients = new HashMap<>(coefficients);
            this.rhs = rhs;
        }

        public Map<Integer, Double> getCoefficients() {
            return coefficients;
        }

        public double getRhs() {
            return rhs;
        }
    }

    private static class EquationSystem {
        private final Map<String, Integer> variables = new LinkedHashMap<>();
        private final List<Equation> equations = new ArrayList<>();

        public void addVariable(String name) {
            getVariable(name);
        }

        public int getVariable(String name) {
            return variables.computeIfAbsent(name, k -> variables.size());
        }

        public void addEquation(Map<String, Double> coefficients, double rhs) {
            Map<Integer, Double> indexed = new HashMap<>();
            for (var entry: coefficients.entrySet()) {
                int index = getVariable(entry.getKey());
                indexed.merge(index, entry.getValue(), Double::sum);
            }
            indexed.values().removeIf(v -> v == 0.0);
            equations.add(new Equation(indexed, rhs));
        }

        public double[][] getAugmentedMatrix() {
            int rows = equations.size();
            int cols = variables.size();

            double[][] matrix = new double[rows][cols + 1];

            for (int i = 0; i < rows; i++) {
                Equation equation = equations.get(i);

                for (var entry : equation.getCoefficients().entrySet()) {
                    matrix[i][entry.getKey()] = entry.getValue();
                }

                matrix[i][cols] = equation.getRhs();
            }

            return matrix;
        }

        public Map<String, Integer> getVariables() {
            return variables;
        }
    }
    
    private static void constructEquationSystems(EquationSystem xSystem, EquationSystem ySystem) {
        for (String node: dependencyMap.values().stream().flatMap(Set::stream).toList()) {
            xSystem.addVariable(node);
            ySystem.addVariable(node);
        }

        for (var entry: instructions.entrySet()) {
            String node = entry.getKey();
            List<Instruction> insList = entry.getValue();

            for (Instruction ins: insList) {
                if (ins instanceof AtLocation at) {
                    xSystem.addEquation(Map.of(node, 1.0), at.x());
                    ySystem.addEquation(Map.of(node, 1.0), at.y());
                } else if (ins instanceof offsetLocation off) {
                    xSystem.addEquation(Map.of(node, 1.0, off.fromNode(), -1.0), off.dx());
                    ySystem.addEquation(Map.of(node, 1.0, off.fromNode(), -1.0), off.dy());
                } else if (ins instanceof halfwayLocation half) {
                    xSystem.addEquation(Map.of(node, 2.0, half.pointA(), -1.0, half.pointB(), -1.0), 0);
                    ySystem.addEquation(Map.of(node, 2.0, half.pointA(), -1.0, half.pointB(), -1.0), 0);
                }
            }
        }
    }

    public static void rref(double[][] matrix) {
        int rows = matrix.length;
        int cols = matrix[0].length - 1; // Exclude RHS

        int pivotRow = 0;

        for (int col = 0; col < cols && pivotRow < rows; col++) {

            // Find the row with the largest absolute pivot
            int bestRow = pivotRow;

            for (int r = pivotRow + 1; r < rows; r++) {
                if (Math.abs(matrix[r][col]) >
                    Math.abs(matrix[bestRow][col])) {
                    bestRow = r;
                }
            }

            // No pivot in this column
            if (Math.abs(matrix[bestRow][col]) < 1e-10)
                continue;

            // Swap rows
            double[] temp = matrix[pivotRow];
            matrix[pivotRow] = matrix[bestRow];
            matrix[bestRow] = temp;

            // Normalize pivot row
            double pivot = matrix[pivotRow][col];

            for (int c = 0; c <= cols; c++) {
                matrix[pivotRow][c] /= pivot;
            }

            // Eliminate all other rows
            for (int r = 0; r < rows; r++) {
                if (r == pivotRow)
                    continue;

                double factor = matrix[r][col];

                for (int c = 0; c <= cols; c++) {
                    matrix[r][c] -= factor * matrix[pivotRow][c];
                }
            }

            pivotRow++;
        }
    }

    public static Map<String, Double> extractSolutions(
        double[][] matrix,
        Map<String, Integer> variables
    ) {
        int rows = matrix.length;
        int cols = variables.size();

        boolean[] pivotColumns = new boolean[cols];
        Map<String, Double> solutions = new LinkedHashMap<>();

        double EPS = 1e-10;

        for (int r = 0; r < rows; r++) {
            int pivot = -1;

            // Find the leading coefficient
            for (int c = 0; c < cols; c++) {
                if (Math.abs(matrix[r][c]) > EPS) {
                    pivot = c;
                    break;
                }
            }

            // Check for inconsistent equation: 0 = nonzero
            if (pivot == -1) {
                if (Math.abs(matrix[r][cols]) > EPS) {
                    throw new IllegalStateException(
                        "Inconsistent equation system!"
                    );
                }
                continue;
            }

            pivotColumns[pivot] = true;
        }

        // Extract variables that are pivots
        for (int r = 0; r < rows; r++) {
            int pivot = -1;

            for (int c = 0; c < cols; c++) {
                if (Math.abs(matrix[r][c]) > EPS) {
                    pivot = c;
                    break;
                }
            }

            if (pivot == -1)
                continue;

            // Check whether this variable depends on free variables
            boolean dependsOnFree = false;

            for (int c = 0; c < cols; c++) {
                if (!pivotColumns[c] &&
                    Math.abs(matrix[r][c]) > EPS) {
                    dependsOnFree = true;
                    break;
                }
            }

            if (!dependsOnFree) {
                String name = null;

                for (var entry : variables.entrySet()) {
                    if (entry.getValue() == pivot) {
                        name = entry.getKey();
                        break;
                    }
                }

                solutions.put(name, matrix[r][cols]);
            }
        }

        return solutions;
    }

	class Part2 {

		/**
		 * Solves the second part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part() {
            EquationSystem xSystem = new EquationSystem();
            EquationSystem ySystem = new EquationSystem();

            constructEquationSystems(xSystem, ySystem);

            double[][] xMatrix = xSystem.getAugmentedMatrix();
            double[][] yMatrix = ySystem.getAugmentedMatrix();

            rref(xMatrix);
            rref(yMatrix);

            Map<String, Double> xSolutions = extractSolutions(xMatrix, xSystem.getVariables());
            Map<String, Double> ySolutions = extractSolutions(yMatrix, ySystem.getVariables());

            for (String node : positionsMap.keySet()) {
                Double x = xSolutions.get(node);
                Double y = ySolutions.get(node);

                if (x != null && y != null) {
                    positionsMap.get(node).setXY(
                        (int) Math.round(x),
                        (int) Math.round(y)
                    );
                }
            }

            Location x = positionsMap.get("X");
			System.out.println("Part 2: " + x.getX() + "," + x.getY());
		}
	}
}

