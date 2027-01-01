# Sample median

Run `make cpp-median`. This C++17 exercise sorts a copy of the observations,
selecting the middle value for odd samples and averaging the middle pair for
even samples. For [1, 2, 100, 200], the median is 51, not an observed value.
For [1, 3, 9], it is 3; replacing 9 with 900 leaves the median unchanged.

This illustrates resistance to an isolated extreme observation. It does not
make the median a measure of portfolio growth, volatility, or tail risk.
Changing enough observations can change it substantially. Observations must
be finite with magnitude at most 1e100; empty samples are rejected rather than
assigned a zero. The bound keeps the middle-pair sum away from overflow.
Floating-point rounding still applies. Complexity is O(n log n) time and O(n)
copy storage. Input order is preserved, but no timestamps or missing-value
policy are inferred. NaN is rejected before sorting.
