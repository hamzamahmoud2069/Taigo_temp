// solveEQU (prefix: solveEQU)
vector<double> solveQuadratic(double a, double b, double c) {
    vector<double> roots;
    double d = b * b - 4 * a * c;
    if (d < 0) return roots;
    if (d == 0) {
        roots.push_back(-b / (2 * a));
        return roots;
    }
    roots.push_back((-b - sqrt(d)) / (2 * a));
    roots.push_back((-b + sqrt(d)) / (2 * a));
    return roots;
}
