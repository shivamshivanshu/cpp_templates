#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <ranges>
#include <set>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using str = string;
using pii = pair<int, int>;
using pl = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
using vpii = vector<pii>;
using vpl = vector<pl>;
using vvi = vector<vi>;
using vvl = vector<vl>;
using vs = vector<string>;
using sl = set<ll>;

#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define all(x) (x).begin(), (x).end()
#define sz(x) static_cast<int>((x).size())
#define sortall(x) std::sort(all(x))
#define sortrev(x) std::sort(all(x), std::greater<>())

namespace contest_io
{

template <typename T>
concept StreamReadable = requires(istream &in, T &value) {
    { in >> value } -> same_as<istream &>;
};

template <typename T>
concept StreamWritable = (!is_array_v<T> || convertible_to<const T &, string_view>) &&
                         requires(ostream &out, const T &value) { out << value; };

template <typename T> struct Reader;

template <typename T>
concept Readable = requires(istream &in, T &value) { Reader<T>::read(in, value); };

template <StreamReadable T> struct Reader<T>
{
    static bool read(istream &in, T &value)
    {
        return static_cast<bool>(in >> value);
    }
};

template <Readable A, Readable B> struct Reader<pair<A, B>>
{
    static bool read(istream &in, pair<A, B> &value)
    {
        return Reader<A>::read(in, value.first) && Reader<B>::read(in, value.second);
    }
};

template <typename R>
concept DirectInputRange =
    ranges::input_range<R> && same_as<ranges::range_reference_t<R>, ranges::range_value_t<R> &> &&
    Readable<ranges::range_value_t<R>>;

template <typename R>
concept ProxyInputRange =
    ranges::input_range<R> && !same_as<remove_cvref_t<ranges::range_reference_t<R>>, ranges::range_value_t<R>> &&
    default_initializable<ranges::range_value_t<R>> && Readable<ranges::range_value_t<R>> &&
    requires(ranges::range_reference_t<R> element, ranges::range_value_t<R> value) { element = std::move(value); };

template <typename R>
    requires(!StreamReadable<R> && (DirectInputRange<R> || ProxyInputRange<R>))
struct Reader<R>
{
    static bool read(istream &in, R &values)
    {
        using Value = ranges::range_value_t<R>;
        for (auto &&element : values)
        {
            if constexpr (DirectInputRange<R>)
            {
                if (!Reader<Value>::read(in, element))
                    return false;
            }
            else
            {
                Value value{};
                if (!Reader<Value>::read(in, value))
                    return false;
                element = std::move(value);
            }
        }
        return true;
    }
};

struct Output
{
    ostream &stream;
    bool debug;
    const char *separator = "";
};

template <typename T> struct Writer;

template <typename T>
concept Writable = requires(Output &out, const T &value) { Writer<remove_cvref_t<T>>::write(out, value); };

template <StreamWritable T> struct Writer<T>
{
    static void write(Output &out, const T &value)
    {
        if (!out.debug)
            out.stream << std::exchange(out.separator, " ");
        out.stream << value;
    }
};

template <Writable A, Writable B> struct Writer<pair<A, B>>
{
    static void write(Output &out, const pair<A, B> &value)
    {
        if (out.debug)
            out.stream << '(';
        Writer<remove_cvref_t<A>>::write(out, value.first);
        if (out.debug)
            out.stream << ", ";
        Writer<remove_cvref_t<B>>::write(out, value.second);
        if (out.debug)
            out.stream << ')';
    }
};

template <typename R>
    requires(!StreamWritable<R> && ranges::input_range<const R> && Writable<ranges::range_reference_t<const R>>)
struct Writer<R>
{
    static void write(Output &out, const R &values)
    {
        if (out.debug)
            out.stream << '[';
        const char *separator = "";
        for (const auto &element : values)
        {
            if (out.debug)
                out.stream << std::exchange(separator, ", ");
            Writer<remove_cvref_t<decltype(element)>>::write(out, element);
        }
        if (out.debug)
            out.stream << ']';
    }
};

} // namespace contest_io

template <contest_io::Readable... Args> bool inp(Args &...args)
{
    return (contest_io::Reader<Args>::read(cin, args) && ...);
}

template <contest_io::Writable... Args> void print(const Args &...args)
{
    [[maybe_unused]] contest_io::Output out{cout, false};
    (contest_io::Writer<remove_cvref_t<Args>>::write(out, args), ...);
    cout << '\n';
}

#ifdef LOCAL_JUDGE
template <contest_io::Writable... Args> void dbg_impl(const char *names, const Args &...args)
{
    [[maybe_unused]] contest_io::Output out{cerr, true};
    cerr << "[" << names << "] =";
    ((cerr << ' ', contest_io::Writer<remove_cvref_t<Args>>::write(out, args)), ...);
    cerr << '\n';
}
#define dbg(...) dbg_impl(#__VA_ARGS__ __VA_OPT__(, ) __VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

template <totally_ordered T> bool chmin(T &a, const T &b)
{
    if (b < a)
    {
        a = b;
        return true;
    }
    return false;
}

template <totally_ordered T> bool chmax(T &a, const T &b)
{
    if (b > a)
    {
        a = b;
        return true;
    }
    return false;
}

std::mt19937_64 rang(static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()));

int rng(int limit)
{
    assert(limit > 0);
    return std::uniform_int_distribution<int>(0, limit - 1)(rang);
}

template <std::integral T> bool isPrime(T n)
{
    if (n <= 3)
        return n > 1;
    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (T divisor = 5; divisor <= n / divisor; divisor += 6)
    {
        if (n % divisor == 0 || n % (divisor + 2) == 0)
            return false;
    }
    return true;
}

inline auto power(ll base, ull exponent, ll modulus) -> ll
{
    assert(modulus > 0);
    base %= modulus;
    if (base < 0)
        base += modulus;

    ll result = 1 % modulus;
    while (exponent > 0)
    {
        if (exponent % 2 != 0)
            result = static_cast<ll>(static_cast<__int128_t>(result) * base % modulus);
        base = static_cast<ll>(static_cast<__int128_t>(base) * base % modulus);
        exponent /= 2;
    }
    return result;
}

inline auto inv(ll value, ll modulus = 1000000007LL) -> std::optional<ll>
{
    assert(modulus > 1);
    value %= modulus;
    if (value < 0)
        value += modulus;

    ll remainder = modulus;
    ll next_remainder = value;
    __int128_t coefficient = 0;
    __int128_t next_coefficient = 1;

    // Track the coefficient of value in each remainder of extended Euclid.
    while (next_remainder != 0)
    {
        const ll quotient = remainder / next_remainder;
        const ll reduced = remainder % next_remainder;
        remainder = next_remainder;
        next_remainder = reduced;

        const __int128_t updated = coefficient - quotient * next_coefficient;
        coefficient = next_coefficient;
        next_coefficient = updated;
    }

    if (remainder != 1)
        return std::nullopt;
    if (coefficient < 0)
        coefficient += modulus;
    return static_cast<ll>(coefficient);
}

struct DSU
{
    explicit DSU(std::size_t n) : parent(n), component_size(n, 1)
    {
        std::iota(parent.begin(), parent.end(), std::size_t{0});
    }

    auto find(std::size_t x) -> std::size_t
    {
        assert(x < parent.size());
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(std::size_t a, std::size_t b)
    {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (component_size[a] < component_size[b])
            std::swap(a, b);
        parent[b] = a;
        component_size[a] += component_size[b];
        return true;
    }

    auto size(std::size_t x) -> std::size_t
    {
        return component_size[find(x)];
    }

  private:
    std::vector<std::size_t> parent, component_size;
};

constexpr ll INF = 1'000'000'000'000'000'000LL;
constexpr ll mod = 1'000'000'007LL;
constexpr int N = 200005, M = N;
constexpr int dx[] = {0, 0, 1, -1};
constexpr int dy[] = {1, -1, 0, 0};
const std::string yes = "YES", no = "NO";

void solve()
{
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_case = 1;
    // std::cin >> test_case;
    for (int tc = 0; tc < test_case; ++tc)
    {
        solve();
    }
}
