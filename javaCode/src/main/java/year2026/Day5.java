package main.java.year2026;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day5 {

    private static interface Button {
        int press(int x);
    }

    private static class NothingButton implements Button {

        @Override
        public int press(int x) {
            return x;
        }
        
    }

    private static class AppendButton implements Button {
        int a;

        public AppendButton(int a) {
            this.a = a;
        }

        @Override
        public int press(int x) {
            return (x * 10) + a;
        }
    }

    private static class MultiplyButton implements Button {
        int a;

        public MultiplyButton(int a) {
            this.a = a;
        }

        @Override 
        public int press(int x) {
            return x * a;
        }
    }

    public static class DivideButton implements Button {
        int a;

        public DivideButton(int a) {
            this.a = a;
        }

        @Override 
        public int press(int x) {
            return Math.floorDiv(x, a);
        }
    }

    public static class ReplaceButton implements Button {
        char a, b;
        public ReplaceButton(int a, int b) {
            this.a = (char) (a + '0');
            this.b = (char) (b + '0');
        }

        @Override
        public int press(int x) {
            String xStr = Integer.toString(x).replace(a, b);
            return Integer.valueOf(xStr);
        }    
    }

    public static class OctalButton implements Button {

        @Override
        public int press(int x) {
            return Integer.valueOf(Integer.toOctalString(x));
        }
        
    }

    public static class BackspaceButton implements Button {

        @Override
        public int press(int x) {
            return Math.floorDiv(x, 10);
        }
        
    }

    public static boolean isNumeric(String s) {
        try {
            Double.parseDouble(s);
            return true;
        } catch (NumberFormatException e) {
            return false;
        }
    }

    private static class Microwave {
        List<Button> buttons = new ArrayList<>();

        public Microwave(List<String> buttonStrings) {
            Pattern p = Pattern.compile("\\[(?:(|\\*|\\/)(\\d+)|(\\d+)->(\\d+)|(oct)|(bksp))\\]");
            for (String buttonString: buttonStrings) {
                Matcher m = p.matcher(buttonString);
                while (m.find()) {
                    String instructionA = m.group(1);

                    // Group 1 + 2 ([a], [*a], [/a])
                    if (instructionA != null) {
                        int a = Integer.valueOf(m.group(2));
                        if (instructionA.isBlank()) buttons.add(new AppendButton(a));
                        else if (instructionA.equals("*")) buttons.add(new MultiplyButton(a));
                        else if (instructionA.equals("/")) buttons.add(new DivideButton(a));
                    }
                    
                    // Group 3 + 4 ([a -> b])
                    if (m.group(3) != null) buttons.add(new ReplaceButton(Integer.valueOf(m.group(3)), Integer.valueOf(m.group(4))));
                    
                    // Group 5 ([oct])
                    if (m.group(5) != null) buttons.add(new OctalButton());

                    // Group 6 ([bksp])
                    else if (m.group(6) != null) buttons.add(new BackspaceButton());
                }
            }
            buttons.add(new NothingButton());
        }

        public Set<Integer> getAllResults(int presses, boolean withoutLarge) {
            Set<Integer> current = new HashSet<>();
            current.add(0);

            for (int i = 0; i < presses; i++) {
                Set<Integer> next = new HashSet<>();

                for (int x: current) {
                    for (Button b: buttons) {
                        int newX = b.press(x);
                        if (!withoutLarge || newX < 10000) next.add(newX);
                        else next.add(x);
                    }
                }
                
                current = next;
            }

            return current;
        }
    }
	
	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day5.txt");
		List<String> puzzle = new ArrayList<>(Arrays.asList(ReadFiles.readLineByLine(puzzleFile).get(0).split(" ")));
        Microwave microwave = new Microwave(puzzle);

		Part1.part(microwave);
		Part2.part(microwave);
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
		public static void part(Microwave microwave) {
            int total = microwave.getAllResults(3, false).stream().mapToInt(Integer::valueOf).sum();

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
		public static void part(Microwave microwave) {
            long previousTotal = 0;
            for (int i = 1; i < 100; i++) {
                long total = microwave.getAllResults(i, true).stream().mapToLong(Long::valueOf).sum();
                if (total == previousTotal) break;
                previousTotal = total;
            }
	
			System.out.println("Part 2: " + previousTotal);
		}
	}
}

