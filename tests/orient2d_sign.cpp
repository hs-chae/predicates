#include <adobe/predicates/predicates.hpp>
#include <cfenv>
#include <cstdio>

int main() {
    if (std::fegetround() != FE_TONEAREST) return 2;
    adobe::predicates::exactinit();
    const double n = 268435458.;
    double a[2] = {n + 1., n}, b[2] = {n, n - 1.}, c[2] = {0., 0.};
    double d[2] = {1., 1.}, e[2] = {2., 2.};
    const double ab = adobe::predicates::orient2d(a, b, c);
    const double ba = adobe::predicates::orient2d(b, a, c);
    const double line = adobe::predicates::orient2d(d, e, c);
    std::printf("A,B,C: %.17g; B,A,C: %.17g; collinear: %.17g; rounding: %d\n", ab, ba, line, std::fegetround());
    return ab < 0. && ba > 0. && line == 0. ? 0 : 1;
}
