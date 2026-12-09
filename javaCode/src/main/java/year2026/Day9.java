package main.java.year2026;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Map;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

// Code taken from u/DeadlyRedCube, I hate directional logic.
public class Day9 {
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day9.txt");
		List<List<String>> puzzle = ReadFiles.readIntoMatrix(puzzleFile);

		Part1.part(puzzle);
		Part2.part(puzzle);
	}
	
	/**
 	* =========================================================================
 	* START OF PART 1
 	* =========================================================================
 	*/

    private enum Type {Open, Obstruction, HLine, VLine, UL, UR, BL, BR};
    private static final Map<Character, Type> typeMap = Map.of(
        '.', Type.Open,
        '#', Type.Obstruction,
        '-', Type.HLine,
        '|', Type.VLine,
        'J', Type.UL,
        'L', Type.UR,
        '7', Type.BL,
        'F', Type.BR
    );
    private static final Map<Type, Character> charMap = Map.of(
        Type.Open, '.',
        Type.Obstruction, '#',
        Type.HLine, '-',
        Type.VLine, '|',
        Type.UL, 'J',
        Type.UR, 'L',
        Type.BL, '7',
        Type.BR, 'F'
    );
    private enum Side {
        None(0), Top(1), Bottom(2), Left(4), Right(8);

        final int value;
        Side(int value) {
            this.value = value;
        }
    };
    private static final Side[] DIRECTIONS = {
        Side.Left, Side.Right, Side.Top, Side.Bottom
    };
    private static final int TOP = 1;
    private static final int BOTTOM = 2;
    private static final int LEFT = 4;
    private static final int RIGHT = 8;

    public static int Side(Side... sides) {
        int result = 0;
        for (Side s: sides) result |= s.value;
        return result;
    }

    public static int connectionFromType(Type t) {
        switch (t) {
            case Open, Obstruction: return 0;
            default: return 0;

            case HLine: return Side(Side.Left, Side.Right);
            case VLine: return Side(Side.Top, Side.Bottom);
            case UL: return Side(Side.Top, Side.Left);
            case UR: return Side(Side.Top, Side.Right);
            case BL: return Side(Side.Bottom, Side.Left);
            case BR: return Side(Side.Bottom, Side.Right);
        }
    }

    public static int BasePrintTime(Type t) {
        switch (t) {
            default: return 0;

            case VLine: return 2;
            case HLine: return 3;
            case UL: return 13; // J
            case UR: return 11; // L
            case BL: return 7;  // 7
            case BR: return 5;  // F
        }
    }

    public static int[] directionFromSide(Side s) {
        switch (s) {
            default: throw new IllegalStateException("Invalid side!");
            case Top: return new int[]{0, -1};
            case Bottom: return new int[]{0, 1};
            case Left: return new int[]{-1, 0};
            case Right: return new int[]{1, 0};
        }
    }

    public static int[] traceDirection(Type t, int[] previous) {
        switch (t) {
            default: return new int[]{0, 0};
            case Type.HLine: return (Arrays.equals(previous, new int[]{-1, 0})) ? new int[]{-1, 0} : new int[]{1, 0};
            case Type.VLine: return (Arrays.equals(previous, new int[]{0, -1})) ? new int[]{0, -1} : new int[]{0, 1};
            case Type.UL: return Arrays.equals(previous, new int[]{1, 0})  ? new int[]{0, -1} : new int[]{-1, 0}; // J
            case Type.UR: return Arrays.equals(previous, new int[]{-1, 0}) ? new int[]{0, -1} : new int[]{1, 0};  // L
            case Type.BL: return Arrays.equals(previous, new int[]{1, 0})  ? new int[]{0, 1}  : new int[]{-1, 0}; // 7
            case Type.BR: return Arrays.equals(previous, new int[]{-1, 0}) ? new int[]{0, 1}  : new int[]{1, 0};  // F
        }
    }

    public static Side opposite(Side s) {
        switch (s) {
            default: throw new IllegalStateException("Invalid side!");
            case Top: return Side.Bottom;
            case Bottom: return Side.Top;
            case Left: return Side.Right;
            case Right: return Side.Left;
        }
    }

    public static Type typeFromConnections(int s) {
        switch (s) {
            case LEFT | TOP: return Type.UL;
            case LEFT | BOTTOM: return Type.BL;
            case LEFT | RIGHT: return Type.HLine;
            case RIGHT | TOP: return Type.UR;
            case RIGHT | BOTTOM: return Type.BR;
            case BOTTOM | TOP: return Type.VLine;
        }
        return Type.Open;
    }

    private static record Exits(int forced, int open) {};
    private static char getChar(List<List<String>> grid, int x, int y) {
        if (y < 0 || y >= grid.size() ||
            x < 0 || x >= grid.get(y).size())
            return '#';

        return grid.get(y).get(x).charAt(0);
    }

    public static Exits getForcedAndOpenExits(List<List<String>> grid, int[] pos) {
        int openExits = 0, forcedExits = 0;

        for (Side dir: DIRECTIONS) {
            int x = pos[0], y = pos[1];
            switch (dir) {
                case Side.Left -> x--;
                case Side.Right -> x++;
                case Side.Top -> y--;
                case Side.Bottom -> y++;
            }

            char c = getChar(grid, x, y);
            if (c == '.') openExits |= dir.value;
            else if ((connectionFromType(typeMap.get(c)) & opposite(dir).value) != 0) forcedExits |= dir.value;
        }

        return new Exits(forcedExits, openExits);
    }

    private static Type tryGetTypeFromForcedAndOpenExits(int forced, int open) {
        Type v = typeFromConnections(forced);
        if (v == Type.Open) v = typeFromConnections(forced | open);
        return v;
    }

    public static long calculateTime(List<List<String>> grid) {
        long time = 0;
        for (int y = 0; y < grid.size(); y++) {
            for (int x = 0; x < grid.get(y).size(); x++) {
                long base = BasePrintTime(typeMap.get(grid.get(y).get(x).charAt(0)));
                long factor = 1L + x * 1000L + y;
                time += base * factor;
            }
        }
        return time;
    }

	class Part1 {

		/**
		 * Solves the first part of the puzzle.
		 * 
		 * @param puzzleLines List of Strings read from the file line-by-line.
		 */
		public static void part(List<List<String>> grid) {
            List<int[]> opens = new ArrayList<>();
            for (int y = 0; y < grid.size(); y++) {
                for (int x = 0; x < grid.get(y).size(); x++) {
                    if (grid.get(y).get(x).charAt(0) == '.') opens.add(new int[]{x, y});
                }
            }

            while (true) {
                List<int[]> remaining = new ArrayList<>();
                for (int[] pos: opens) {
                    Exits exits = getForcedAndOpenExits(grid, pos);
                    Type v = tryGetTypeFromForcedAndOpenExits(exits.forced(), exits.open());

                    if (v != Type.Open) grid.get(pos[1]).set(pos[0], String.valueOf(charMap.get(v)));
                    else remaining.add(pos);
                }

                if (remaining.size() == opens.size()) break;
                opens = remaining;
            }

			System.out.println("Part 1: " + calculateTime(grid));
		}
	}
	
	/**
	 * =========================================================================
	 * START OF PART 2
	 * =========================================================================
	 */

	class Part2 {

        public static void part(List<List<String>> grid) {
            // Part 1 filled in whatever it could in place, so rebuild the open list from the grid.
            List<int[]> opens = new ArrayList<>();
            for (int y = 0; y < grid.size(); y++) {
                for (int x = 0; x < grid.get(y).size(); x++) {
                    if (getChar(grid, x, y) == '.') opens.add(new int[]{x, y});
                }
            }

            while (!opens.isEmpty()) {
                List<int[]> remaining = new ArrayList<>();
                for (int[] pos : opens) {
                    if (!tryPlace(grid, pos)) remaining.add(pos);
                }

                // The C++ would spin forever here, so fail loudly instead.
                if (remaining.size() == opens.size())
                    throw new IllegalStateException("No progress, " + remaining.size() + " cells left");
                opens = remaining;
            }

            System.out.println("Part 2: " + calculateTime(grid));
        }

        /** Tries to fix the piece at pos. Returns true if one was placed. */
        private static boolean tryPlace(List<List<String>> grid, int[] pos) {
            Exits exits = getForcedAndOpenExits(grid, pos);
            int forced = exits.forced();
            int open = exits.open(); // local copy, because we clear bits below

            // Same check as part 1.
            Type v = tryGetTypeFromForcedAndOpenExits(forced, open);
            if (v != Type.Open) {
                place(grid, pos, v);
                return true;
            }

            // No forced exit means we can't decide yet. More than 2 open exits can't be resolved either.
            if (forced == 0 || Integer.bitCount(open) > 2) return false;

            assert Integer.bitCount(forced) == 1;
            assert Integer.bitCount(open) == 2;

            for (Side e : DIRECTIONS) {
                if ((open & e.value) == 0) continue;

                int[] ed = directionFromSide(e);
                int nx = pos[0] + ed[0], ny = pos[1] + ed[1];

                for (Side o : DIRECTIONS) {
                    int[] od = directionFromSide(o);
                    int[] prevDir = {-od[0], -od[1]};
                    int tx = nx - od[0], ty = ny - od[1];

                    char c = getChar(grid, tx, ty);
                    if ((connectionFromType(typeMap.get(c)) & o.value) == 0) continue;

                    // Follow the trace and see if it leads back to pos.
                    while ((c = getChar(grid, tx, ty)) != '.' && c != '#') {
                        int[] nd = traceDirection(typeMap.get(c), prevDir);
                        tx += nd[0];
                        ty += nd[1];
                        prevDir = nd;
                        if (tx == pos[0] && ty == pos[1]) {
                            open &= ~e.value; // this direction would close the loop too early
                            break;
                        }
                    }
                }
            }

            if (Integer.bitCount(open) == 1) {
                Type piece = typeFromConnections(open | forced);
                assert piece != Type.Open;
                place(grid, pos, piece);
                return true;
            }
            return false;
        }

        private static void place(List<List<String>> grid, int[] pos, Type t) {
            grid.get(pos[1]).set(pos[0], String.valueOf(charMap.get(t)));
        }
    }
}

