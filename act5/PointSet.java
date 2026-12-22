/*****************************************************************/
/* NAME: Sayed Jalal Sayed M Nasim                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: PointSet.java                                           */
/* DATE: 04/17/2026                                              */
/*****************************************************************/

import java.io.File;
import java.io.FileNotFoundException;
import java.util.ArrayList;
import java.util.Scanner;

public class PointSet {
    private ArrayList<Point> points;
    private boolean is3D;

    public PointSet() {
        points = new ArrayList<Point>();
        is3D = false;
    }

    public void loadFromFile(String filename, boolean threeD) throws FileNotFoundException {
        Scanner input = new Scanner(new File(filename));
        points.clear();
        is3D = threeD;

        while (input.hasNext()) {
            int x = input.nextInt();
            int y = input.nextInt();

            if (is3D) {
                int z = input.nextInt();
                points.add(new Point3D(x, y, z));
            } else {
                points.add(new Point(x, y));
            }
        }

        input.close();
    }

    public int size() {
        return points.size();
    }

    public ArrayList<Point> getPoints() {
        return points;
    }

    public ArrayList<Point> getUniquePoints() {
        ArrayList<Point> unique = new ArrayList<Point>();

        for (int i = 0; i < points.size(); i++) {
            Point current = points.get(i);
            boolean found = false;

            for (int j = 0; j < unique.size(); j++) {
                if (current.equals(unique.get(j))) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                unique.add(current);
            }
        }

        return unique;
    }

    public ArrayList<PointPair> getClosestPairs() {
        ArrayList<Point> unique = getUniquePoints();
        ArrayList<PointPair> pairs = new ArrayList<PointPair>();

        if (unique.size() < 2) {
            return pairs;
        }

        double min = unique.get(0).distance(unique.get(1));

        for (int i = 0; i < unique.size(); i++) {
            for (int j = i + 1; j < unique.size(); j++) {
                double d = unique.get(i).distance(unique.get(j));

                if (d < min) {
                    min = d;
                }
            }
        }

        for (int i = 0; i < unique.size(); i++) {
            for (int j = i + 1; j < unique.size(); j++) {
                double d = unique.get(i).distance(unique.get(j));

                if (Math.abs(d - min) < 0.0000001) {
                    pairs.add(new PointPair(unique.get(i), unique.get(j), d));
                }
            }
        }

        return pairs;
    }

    public ArrayList<PointPair> getFarthestPairs() {
        ArrayList<Point> unique = getUniquePoints();
        ArrayList<PointPair> pairs = new ArrayList<PointPair>();

        if (unique.size() < 2) {
            return pairs;
        }

        double max = unique.get(0).distance(unique.get(1));

        for (int i = 0; i < unique.size(); i++) {
            for (int j = i + 1; j < unique.size(); j++) {
                double d = unique.get(i).distance(unique.get(j));

                if (d > max) {
                    max = d;
                }
            }
        }

        for (int i = 0; i < unique.size(); i++) {
            for (int j = i + 1; j < unique.size(); j++) {
                double d = unique.get(i).distance(unique.get(j));

                if (Math.abs(d - max) < 0.0000001) {
                    pairs.add(new PointPair(unique.get(i), unique.get(j), d));
                }
            }
        }

        return pairs;
    }

    public double getMinimumDistance() {
        ArrayList<PointPair> pairs = getClosestPairs();

        if (pairs.size() == 0) {
            return 0.0;
        }

        return pairs.get(0).getDistance();
    }

    public double getMaximumDistance() {
        ArrayList<PointPair> pairs = getFarthestPairs();

        if (pairs.size() == 0) {
            return 0.0;
        }

        return pairs.get(0).getDistance();
    }

    public Point centroid() {
        ArrayList<Point> unique = getUniquePoints();

        if (unique.size() == 0) {
            if (is3D) {
                return new Point3D(0, 0, 0);
            } else {
                return new Point(0, 0);
            }
        }

        double sumX = 0;
        double sumY = 0;
        double sumZ = 0;

        for (int i = 0; i < unique.size(); i++) {
            Point p = unique.get(i);
            sumX = sumX + p.getX();
            sumY = sumY + p.getY();

            if (p instanceof Point3D) {
                sumZ = sumZ + ((Point3D)p).getZ();
            }
        }

        int avgX = (int)Math.round(sumX / unique.size());
        int avgY = (int)Math.round(sumY / unique.size());

        if (is3D) {
            int avgZ = (int)Math.round(sumZ / unique.size());
            return new Point3D(avgX, avgY, avgZ);
        } else {
            return new Point(avgX, avgY);
        }
    }

    public Point closestToCentroid() {
        ArrayList<Point> unique = getUniquePoints();

        if (unique.size() == 0) {
            return null;
        }

        Point center = centroid();
        Point closest = unique.get(0);
        double min = closest.distance(center);

        for (int i = 1; i < unique.size(); i++) {
            double d = unique.get(i).distance(center);

            if (d < min) {
                min = d;
                closest = unique.get(i);
            }
        }

        return closest;
    }

    public double distanceToCentroid(Point p) {
        if (p == null) {
            return 0.0;
        }

        Point center = centroid();
        return p.distance(center);
    }

    public ArrayList<DuplicateCount> getDuplicates() {
        ArrayList<DuplicateCount> duplicates = new ArrayList<DuplicateCount>();
        ArrayList<Point> checked = new ArrayList<Point>();

        for (int i = 0; i < points.size(); i++) {
            Point current = points.get(i);
            boolean alreadyChecked = false;

            for (int j = 0; j < checked.size(); j++) {
                if (current.equals(checked.get(j))) {
                    alreadyChecked = true;
                    break;
                }
            }

            if (!alreadyChecked) {
                int count = 0;

                for (int k = 0; k < points.size(); k++) {
                    if (current.equals(points.get(k))) {
                        count++;
                    }
                }

                if (count > 1) {
                    duplicates.add(new DuplicateCount(current, count));
                }

                checked.add(current);
            }
        }

        return duplicates;
    }

    public static class PointPair {
        private Point first;
        private Point second;
        private double distance;

        public PointPair(Point first, Point second, double distance) {
            this.first = first;
            this.second = second;
            this.distance = distance;
        }

        public Point getFirst() {
            return first;
        }

        public Point getSecond() {
            return second;
        }

        public double getDistance() {
            return distance;
        }

        public String toString() {
            return first + ", " + second;
        }
    }

    public static class DuplicateCount {
        private Point point;
        private int count;

        public DuplicateCount(Point point, int count) {
            this.point = point;
            this.count = count;
        }

        public Point getPoint() {
            return point;
        }

        public int getCount() {
            return count;
        }
    }
}
