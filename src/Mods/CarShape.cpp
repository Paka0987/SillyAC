#include "CarShape.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace Silly::CarShape {
    using Canvas::Colour;

    namespace {
        constexpr float kPi = 3.14159265f;
        constexpr float kTube = 0.082f;
        constexpr float kDial = 0.335f;
        constexpr float kSweep = 270.0f;
        constexpr float kFirst = 225.0f;
        constexpr float kRed = 0.88f;

        const Colour kLeather{0.1f, 0.1f, 0.112f, 1.0f};
        const Colour kMetal{0.36f, 0.37f, 0.41f, 1.0f};
        const Colour kPlastic{0.07f, 0.07f, 0.08f, 1.0f};
        const Colour kFace{0.03f, 0.03f, 0.045f, 1.0f};
        const Colour kWhite{0.95f, 0.95f, 0.98f, 1.0f};
        const Colour kSoft{0.6f, 0.61f, 0.66f, 1.0f};
        const Colour kWarn{0.95f, 0.16f, 0.14f, 1.0f};

        struct Vec {
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;

            Vec operator+(const Vec& o) const { return {x + o.x, y + o.y, z + o.z}; }
            Vec operator-(const Vec& o) const { return {x - o.x, y - o.y, z - o.z}; }
            Vec operator*(float s) const { return {x * s, y * s, z * s}; }
        };

        float Dot(const Vec& a, const Vec& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
        Vec Cross(const Vec& a, const Vec& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

        Vec Unit(const Vec& v) {
            const float length = std::sqrt(Dot(v, v));
            return length > 1.0e-6f ? v * (1.0f / length) : Vec{0.0f, 0.0f, -1.0f};
        }

        struct Finish {
            Colour base;
            float gloss = 0.2f;
            float sharp = 20.0f;
        };

        Colour Lit(const Finish& finish, const Vec& normal) {
            static const Vec key = Unit({-0.4f, 0.85f, -0.6f});
            static const Vec fill = Unit({0.7f, -0.15f, -0.6f});
            static const Vec half = Unit(key + Unit({0.0f, 0.4f, -0.9f}));
            const float light = 0.34f + 0.85f * std::max(Dot(normal, key), 0.0f) + 0.22f * std::max(Dot(normal, fill), 0.0f);
            const float shine = finish.gloss * std::pow(std::max(Dot(normal, half), 0.0f), finish.sharp);
            Colour colour = finish.base;
            for (int i = 0; i < 3; ++i) colour[i] = std::clamp(colour[i] * light + shine, 0.0f, 1.0f);
            return colour;
        }

        class Clay {
        public:
            int Put(const Vec& at, const Vec& normal, const Finish& finish) {
                points.push_back(at);
                shades.push_back(Lit(finish, normal));
                return static_cast<int>(points.size()) - 1;
            }

            void Quad(int a, int b, int c, int d) {
                faces.push_back({a, b, c});
                faces.push_back({a, c, d});
            }

            void Flat(const Vec& a, const Vec& b, const Vec& c, const Vec& d, const Finish& finish) {
                Vec normal = Unit(Cross(b - a, c - a));
                if (normal.z > 0.0f) normal = normal * -1.0f;
                Quad(Put(a, normal, finish), Put(b, normal, finish), Put(c, normal, finish), Put(d, normal, finish));
            }

            void Wall(const Vec& a, const Vec& b, const Vec& c, const Vec& d, const Vec& out, const Finish& finish) {
                const Vec normal = Unit(out);
                Quad(Put(a, normal, finish), Put(b, normal, finish), Put(c, normal, finish), Put(d, normal, finish));
            }

            void Torus(const Vec& centre, float radius, float tube, float from, float to, int around, int sides, const Finish& finish) {
                const int first = static_cast<int>(points.size());
                for (int i = 0; i <= around; ++i) {
                    const float turn = from + (to - from) * static_cast<float>(i) / static_cast<float>(around);
                    const Vec out{std::cos(turn), std::sin(turn), 0.0f};
                    for (int k = 0; k < sides; ++k) {
                        const float angle = 2.0f * kPi * static_cast<float>(k) / static_cast<float>(sides);
                        const Vec normal = out * std::cos(angle) + Vec{0.0f, 0.0f, 1.0f} * std::sin(angle);
                        Put(centre + out * radius + normal * tube, normal, finish);
                    }
                }
                for (int i = 0; i < around; ++i) {
                    for (int k = 0; k < sides; ++k) {
                        const int next = (k + 1) % sides;
                        Quad(first + i * sides + k, first + (i + 1) * sides + k, first + (i + 1) * sides + next, first + i * sides + next);
                    }
                }
            }

            void Spin(const Vec& centre, const std::vector<std::array<float, 2>>& profile, int around, const Finish& finish) {
                const int first = static_cast<int>(points.size());
                const int rows = static_cast<int>(profile.size());
                for (int row = 0; row < rows; ++row) {
                    const auto& before = profile[static_cast<std::size_t>(std::max(row - 1, 0))];
                    const auto& after = profile[static_cast<std::size_t>(std::min(row + 1, rows - 1))];
                    const float along = after[0] - before[0];
                    const float deep = after[1] - before[1];
                    for (int i = 0; i < around; ++i) {
                        const float turn = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(around);
                        const Vec out{std::cos(turn), std::sin(turn), 0.0f};
                        const Vec at = centre + out * profile[static_cast<std::size_t>(row)][0] + Vec{0.0f, 0.0f, profile[static_cast<std::size_t>(row)][1]};
                        Put(at, Unit(out * deep + Vec{0.0f, 0.0f, -along}), finish);
                    }
                }
                for (int row = 0; row + 1 < rows; ++row) {
                    for (int i = 0; i < around; ++i) {
                        const int next = (i + 1) % around;
                        Quad(first + row * around + i, first + (row + 1) * around + i, first + (row + 1) * around + next, first + row * around + next);
                    }
                }
            }

            void Rod(const Vec& from, const Vec& to, float thick, float thin, int sides, const Finish& finish) {
                const Vec way = Unit(to - from);
                const Vec side = Unit(Cross(way, std::fabs(way.y) > 0.9f ? Vec{1.0f, 0.0f, 0.0f} : Vec{0.0f, 1.0f, 0.0f}));
                const Vec up = Cross(side, way);
                const int first = static_cast<int>(points.size());
                for (const bool end : {false, true}) {
                    for (int k = 0; k < sides; ++k) {
                        const float angle = 2.0f * kPi * static_cast<float>(k) / static_cast<float>(sides);
                        const Vec normal = side * std::cos(angle) + up * std::sin(angle);
                        Put((end ? to : from) + normal * (end ? thin : thick), normal, finish);
                    }
                }
                for (int k = 0; k < sides; ++k) Quad(first + k, first + sides + k, first + sides + (k + 1) % sides, first + (k + 1) % sides);
            }

            void Pour(Canvas::Mesh& mesh) const {
                const Pack::Font& font = Pack::LoadFont();
                const int base = static_cast<int>(mesh.positions.size() / 3);
                for (std::size_t i = 0; i < points.size(); ++i) {
                    mesh.positions.insert(mesh.positions.end(), {points[i].x, points[i].y, points[i].z});
                    mesh.uvs.insert(mesh.uvs.end(), {font.white[0], font.white[1]});
                    mesh.colours.insert(mesh.colours.end(), shades[i].begin(), shades[i].end());
                }
                std::vector<int> order(faces.size());
                std::iota(order.begin(), order.end(), 0);
                const auto depth = [&](int face) {
                    const auto& corners = faces[static_cast<std::size_t>(face)];
                    return points[static_cast<std::size_t>(corners[0])].z + points[static_cast<std::size_t>(corners[1])].z + points[static_cast<std::size_t>(corners[2])].z;
                };
                std::stable_sort(order.begin(), order.end(), [&](int left, int right) { return depth(left) > depth(right); });
                for (const int face : order) for (const int corner : faces[static_cast<std::size_t>(face)]) mesh.triangles.push_back(base + corner);
            }

        private:
            std::vector<Vec> points;
            std::vector<Colour> shades;
            std::vector<std::array<int, 3>> faces;
        };

        constexpr float kSpokeFrom = 0.22f;
        constexpr float kSpokeTo = 0.95f;

        float SpokeFront(float share) { return 0.12f - 0.095f * share * share * (3.0f - 2.0f * share); }

        void Spoke(Clay& clay, Clay& marks, float turn, float wide) {
            constexpr int kSteps = 9;
            constexpr float kThick = 0.06f;
            constexpr float kBevel = 0.024f;
            const Finish metal{kMetal, 0.45f, 14.0f};
            const Vec out{std::cos(turn), std::sin(turn), 0.0f};
            const Vec across{-out.y, out.x, 0.0f};
            std::array<std::array<Vec, 6>, kSteps + 1> rows;
            for (int i = 0; i <= kSteps; ++i) {
                const float share = static_cast<float>(i) / kSteps;
                const float middle = 2.0f * share - 1.0f;
                const float half = wide * (0.62f + 0.38f * middle * middle);
                const float front = SpokeFront(share);
                const Vec centre = out * (kSpokeFrom + (kSpokeTo - kSpokeFrom) * share);
                const auto at = [&](float side, float deep) { return centre + across * side + Vec{0.0f, 0.0f, front + deep}; };
                rows[static_cast<std::size_t>(i)] = {at(-half, kThick), at(-half, kBevel), at(-half + kBevel, 0.0f), at(half - kBevel, 0.0f), at(half, kBevel), at(half, kThick)};
            }
            for (std::size_t i = 0; i < kSteps; ++i) {
                for (std::size_t k = 0; k + 1 < 6; ++k) clay.Flat(rows[i][k], rows[i + 1][k], rows[i + 1][k + 1], rows[i][k + 1], metal);
            }
            const Finish hole{{0.02f, 0.02f, 0.025f, 1.0f}, 0.0f, 1.0f};
            const Finish lip{{0.62f, 0.63f, 0.68f, 1.0f}, 0.3f, 10.0f};
            for (int i = 0; i < 3; ++i) {
                const float share = 0.36f + 0.2f * static_cast<float>(i);
                const Vec centre = out * (kSpokeFrom + (kSpokeTo - kSpokeFrom) * share) + Vec{0.0f, 0.0f, SpokeFront(share)};
                const float size = wide * (0.3f - 0.035f * static_cast<float>(i));
                marks.Spin(centre + Vec{0.0f, 0.0f, -0.004f}, {{0.001f, 0.0f}, {size * 1.22f, 0.0f}}, 18, lip);
                marks.Spin(centre + Vec{0.0f, 0.0f, -0.007f}, {{0.001f, 0.0f}, {size, 0.0f}}, 18, hole);
            }
        }

        int Thousands(float redline) { return std::clamp(static_cast<int>(std::ceil(redline / 1000.0f + 0.2f)), 2, 16); }

        float DialAngle(float rpm, float redline) {
            const float share = std::clamp(rpm / (static_cast<float>(Thousands(redline)) * 1000.0f), 0.0f, 1.02f);
            return kFirst - kSweep * share;
        }

        void DrawDial(Canvas::Mesh& mesh, const Colour& accent, float redline) {
            Canvas::Painter paint(mesh, Pack::LoadFont());
            paint.unit = kDial;
            paint.originY = -kDialUp / kDial;
            paint.depth = kDialBack - 0.004f;
            constexpr float kFine = kPi / 40.0f;
            const auto radians = [](float degrees) { return degrees / 180.0f * kPi; };
            paint.Arc(0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 2.0f * kPi, kFace, kFine);
            const float red = DialAngle(redline * kRed, redline);
            const float last = kFirst - kSweep;
            paint.Arc(0.0f, 0.0f, 0.9f, 0.95f, radians(red), radians(kFirst), accent, kFine);
            paint.Arc(0.0f, 0.0f, 0.88f, 0.95f, radians(last), radians(red), kWarn, kFine);
            const int most = Thousands(redline);
            const int step = most > 9 ? 2 : 1;
            for (int i = 0; i <= most * 2; ++i) {
                const float angle = radians(DialAngle(static_cast<float>(i) * 500.0f, redline));
                const bool big = i % (2 * step) == 0;
                if (!big && most > 9 && i % 2 != 0) continue;
                const float inner = big ? 0.76f : 0.82f;
                const float x = std::cos(angle);
                const float y = std::sin(angle);
                paint.Line(x * inner, y * inner, x * 0.88f, y * 0.88f, big ? 0.026f : 0.014f, static_cast<float>(i) * 500.0f > redline * kRed ? kWarn : kWhite);
                if (big) paint.Text({x * 0.62f - 0.14f, y * 0.62f - 0.11f, 0.28f, 0.22f}, std::to_string(i / 2), 0.19f, kSoft);
            }
        }
    }

    Canvas::Mesh Ring() {
        Clay clay;
        clay.Torus({}, 1.0f, kTube, 0.0f, 2.0f * kPi, 80, 16, {kLeather, 0.4f, 14.0f});
        Canvas::Mesh mesh;
        clay.Pour(mesh);
        return mesh;
    }

    Canvas::Mesh Trim(const Colour& accent) {
        Clay clay;
        constexpr float kHalf = 0.085f;
        clay.Torus({}, 1.0f, kTube * 1.05f, kPi * 0.5f - kHalf, kPi * 0.5f + kHalf, 6, 16, {accent, 0.35f, 16.0f});
        const Finish thread{Canvas::Mix(accent, kWhite, 0.25f), 0.0f, 1.0f};
        constexpr int kStitches = 72;
        constexpr float kLift = kTube * 1.03f;
        for (int i = 0; i < kStitches; ++i) {
            const float turn = 2.0f * kPi * (static_cast<float>(i) + 0.5f) / kStitches;
            const float away = std::fabs(std::remainder(turn - kPi * 0.5f, 2.0f * kPi));
            if (away < kHalf + 0.03f) continue;
            const auto at = [&](float along, float around) {
                const Vec out{std::cos(turn + along), std::sin(turn + along), 0.0f};
                return out * (1.0f - std::cos(around) * kLift) + Vec{0.0f, 0.0f, -std::sin(around) * kLift};
            };
            clay.Flat(at(-0.012f, 0.62f), at(-0.004f, 0.9f), at(0.012f, 0.9f), at(0.004f, 0.62f), thread);
        }
        Canvas::Mesh mesh;
        clay.Pour(mesh);
        return mesh;
    }

    Canvas::Mesh Spokes(const Colour& accent) {
        Clay spokes;
        Clay marks;
        Clay clay;
        Spoke(spokes, marks, 0.0f, 0.16f);
        Spoke(spokes, marks, kPi, 0.16f);
        Spoke(spokes, marks, kPi * 1.5f, 0.14f);
        clay.Spin({}, {{0.262f, 0.078f}, {0.29f, 0.084f}, {0.312f, 0.105f}, {0.318f, 0.2f}}, 40, {kMetal, 0.5f, 12.0f});
        clay.Spin({}, {{0.24f, 0.074f}, {0.262f, 0.077f}}, 40, {accent, 0.3f, 10.0f});
        clay.Spin({}, {{0.001f, 0.036f}, {0.08f, 0.038f}, {0.15f, 0.045f}, {0.21f, 0.058f}, {0.24f, 0.073f}}, 40, {kLeather, 0.28f, 10.0f});
        Canvas::Mesh mesh;
        for (const Clay* part : {&spokes, &marks, &clay}) part->Pour(mesh);
        Canvas::Painter paint(mesh, Pack::LoadFont());
        paint.depth = 0.032f;
        paint.Text({-0.22f, -0.07f, 0.44f, 0.14f}, "SILLY", 0.115f, kWhite);
        return mesh;
    }

    Canvas::Mesh Base(const Colour& accent, float redline, bool gauge) {
        Clay clay;
        const Finish plastic{kPlastic, 0.18f, 12.0f};
        clay.Rod({0.0f, 0.0f, 1.35f}, {0.0f, 0.0f, 0.16f}, 0.2f, 0.17f, 24, plastic);
        clay.Rod({-0.1f, 0.05f, 0.36f}, {-0.78f, 0.13f, 0.34f}, 0.032f, 0.026f, 10, plastic);
        clay.Rod({0.1f, 0.05f, 0.36f}, {0.78f, 0.13f, 0.34f}, 0.032f, 0.026f, 10, plastic);
        clay.Rod({-0.6f, 0.108f, 0.345f}, {-0.8f, 0.132f, 0.339f}, 0.044f, 0.04f, 10, {{0.2f, 0.2f, 0.22f, 1.0f}, 0.2f, 12.0f});
        clay.Rod({0.6f, 0.108f, 0.345f}, {0.8f, 0.132f, 0.339f}, 0.044f, 0.04f, 10, {{0.2f, 0.2f, 0.22f, 1.0f}, 0.2f, 12.0f});
        Canvas::Mesh mesh;
        if (gauge) {
            const Vec middle{0.0f, kDialUp, 0.0f};
            for (const float side : {-1.0f, 1.0f}) {
                clay.Wall({side * 0.13f, 0.1f, 0.56f}, {side * 0.13f, 0.34f, 0.56f}, {side * 0.16f, 0.34f, 0.8f}, {side * 0.16f, 0.1f, 0.8f}, {side, 0.0f, -0.2f}, plastic);
            }
            clay.Wall({-0.13f, 0.1f, 0.56f}, {-0.13f, 0.34f, 0.56f}, {0.13f, 0.34f, 0.56f}, {0.13f, 0.1f, 0.56f}, {0.0f, 0.2f, -1.0f}, plastic);
            clay.Spin(middle, {{0.35f, 0.49f}, {0.385f, 0.474f}, {0.41f, 0.485f}, {0.418f, 0.52f}, {0.4f, 0.8f}}, 44, {kPlastic, 0.5f, 14.0f});
        }
        clay.Pour(mesh);
        if (gauge) DrawDial(mesh, accent, redline);
        return mesh;
    }

    Canvas::Mesh Readout(const Dial& dial, const Colour& accent) {
        Canvas::Mesh mesh;
        Canvas::Painter paint(mesh, Pack::LoadFont());
        paint.unit = kDial;
        paint.originY = -kDialUp / kDial;
        paint.depth = kDialBack - 0.007f;
        const std::string gear = dial.gear < 0 ? "R" : dial.gear == 0 ? "N" : std::to_string(dial.gear);
        paint.Text({-0.25f, 0.13f, 0.5f, 0.38f}, gear, 0.36f, dial.gear < 0 ? kWarn : Canvas::Mix(accent, kWhite, 0.35f));
        paint.Text({-0.36f, -0.67f, 0.72f, 0.52f}, std::to_string(dial.speed), dial.speed > 99 ? 0.4f : 0.5f, kWhite);
        paint.Text({-0.35f, -0.9f, 0.7f, 0.22f}, dial.miles ? "mph" : "km/h", 0.18f, kSoft);
        return mesh;
    }

    Canvas::Mesh Needle() {
        Canvas::Mesh mesh;
        Canvas::Painter paint(mesh, Pack::LoadFont());
        paint.unit = kDial;
        paint.Shape({{-0.022f, 0.46f}, {0.022f, 0.46f}, {0.011f, 0.86f}, {-0.011f, 0.86f}}, kWarn);
        return mesh;
    }

    float NeedleTurn(float rpm, float redline) { return DialAngle(rpm, redline) - 90.0f; }
}
