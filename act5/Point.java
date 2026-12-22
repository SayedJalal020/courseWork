/*****************************************************************/
/* NAME: Sayed Jalal Sayed M Nasim                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: Point.java                                              */
/* DATE: 04/16/2026                                              */
/*****************************************************************/

public class Point {
    private int x;
    private int y;

    public Point() {
        this(0, 0);
    }

    public Point(int x, int y) {
        setX(x);
        setY(y);
    }

    public int getX() {
        return x;
    }

    public int getY() {
        return y;
    }

    public void setX(int x) {
        this.x = x;
    }

    public void setY(int y) {
        this.y = y;
    }

    public double distance(Point p2) {
        int dx = this.x - p2.x;
        int dy = this.y - p2.y;
        return Math.sqrt(dx * dx + dy * dy);
    }

    @Override
    public boolean equals(Object other) {
        if (other == null) {
            return false;
        }

        if (other == this) {
            return true;
        }

        if (!(other instanceof Point)) {
            return false;
        }

        Point p2 = (Point) other;
        return this.x == p2.x && this.y == p2.y;
    }

    @Override
    public int hashCode() {
        int result = 17;
        result = 31 * result + x;
        result = 31 * result + y;
        return result;
    }

    @Override
    public String toString() {
        return "(" + this.x + "," + this.y + ")";
    }
}

