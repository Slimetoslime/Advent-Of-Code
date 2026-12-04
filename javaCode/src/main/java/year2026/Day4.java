package main.java.year2026;

import java.io.File;
import java.util.List;

import main.java.universalFunctions.ReadFiles;

/**
 * =========================================================================
 * RUNNER CODE
 * =========================================================================
 */

public class Day4 {
	
    private static class Barcode {
        String barcode;
        String subcode;

        public Barcode(String s) {
            this.barcode = s;
            this.subcode = getShortestSubcode();
        }

        private String getShortestSubcode() {
            for (int ssLen = 1; ssLen <= barcode.length(); ssLen++) {
                StringBuilder candidate = new StringBuilder(new String(new char[ssLen]).replace('\0', '?'));
                boolean valid = true;
                for (int i = 0; i < barcode.length(); i++) {
                    char sChar = barcode.charAt(i);
                    if (sChar == '?') continue;

                    int ssIndex = i % ssLen;
                    char ssChar = candidate.charAt(ssIndex);
                    if (ssChar == '?') candidate.setCharAt(ssIndex, sChar);
                    else if (ssChar != sChar) {
                        valid = false;
                        break;
                    }
                }
                if (valid) return candidate.toString();
            }
            return null;
        }
    }

	public static void main(String[] args) {
		File puzzleFile = new File("input/2026/Day4.txt");
		List<String> puzzle = ReadFiles.readLineByLine(puzzleFile);
        List<Barcode> barcodes = puzzle.stream().map(Barcode::new).toList();

		Part1.part(barcodes);
		Part2.part(puzzle);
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
		public static void part(List<Barcode> barcodes) {
            int total = 0;
            for (Barcode b: barcodes) {
                total += b.subcode.length();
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
		public static void part(List<String> barcodeStrings) {
            String bigString = String.join("", barcodeStrings);
            Barcode bigBarcode = new Barcode(bigString);
	
			System.out.println("Part 2: " + bigBarcode.subcode.length());
		}
	}
}

