class App {
    public static void main(String[] args) {

    Point p1 = new Point();
    Triangle t1 = new Triangle();
    p1.set(2, 3);
    t1.set(1, 2, 3, 4, 5, 6);
    p1.print();
    t1.print();
    System.out.println("Area of the triangle: " + t1.area());
    Point p2 = t1.get(1);
    p2.print();
    System.out.println("Distance from p1 to p2: " + p1.dist(p2));
    System.out.println("Are p1 and p2 equal? " + p1.equal(p2));
    Triangle t2 = new Triangle();
    t2.set(1, 2, 3, 4, 5, 6);
    System.out.println("Are t1 and t2 the same? " + t1.isTheSame(t2));
    System.out.println("Are t1 and t2 equilateral? " + t1.equal(t2));
   }
}

class Point {
    int x;
    int y;
    Point() {
      System.out.println("A new point with x: " + x +
                         " and y: " + y + " is made.");
    }
    void set(int X, int Y) {
        x = X;
        y = Y;
    }
    void print() {
        printInfo();
    }
    private void printInfo() {
        System.out.println("Point coordinates: (" + x + ", " + y + ")");
    }
    int dist(Point p) {
        return (int) Math.sqrt(Math.pow((p.x - x), 2) + Math.pow((p.y - y), 2));
    }
    boolean equal(Point p) {
        return (p.x == x) && (p.y == y);
    }
}
class Triangle {
    Point A = new Point();
    Point B = new Point();
    Point G = new Point();
    Triangle() {
        System.out.println("A new triangle with default points is made.");
    }
    void set(int Ax, int Ay, int Bx, int By, int Gx, int Gy) {
        A.set(Ax, Ay);
        B.set(Bx, By);
        G.set(Gx, Gy);
    }
    void print() {
        System.out.println("Triangle points:");
        A.print();
        B.print();
        G.print();
    }
    Point get(int index) {
        if (index == 0) {
            return A;
        }
        else if (index == 1) {
            return B;
        }
        else {
            return G;
        }
    }
    int area() {
        int side1 = A.dist(B);
        int side2 = B.dist(G);
        int side3 = G.dist(A);
        int s = (side1 + side2 + side3) / 2;
        return (int) Math.sqrt(s * (s - side1) * (s - side2) * (s - side3));
    }
    boolean equal(Triangle t) {
        return this.equil() && t.equil();   
    }
    
    boolean equil() {
        int side1 = A.dist(B);
        int side2 = B.dist(G);
        int side3 = G.dist(A);
        return (side1 == side2) && (side2 == side3);
    }
    boolean isTheSame(Triangle t) {
        return A.equal(t.A) && B.equal(t.B) && G.equal(t.G);
    }

}