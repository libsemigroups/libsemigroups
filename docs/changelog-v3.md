# Changelog - version 3

## v3.7.0 (released 24/12/2026)

This release contains a great many bug fixes, improvements, and new features:

* words: fix CTAD for older libc++ by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/988
* Some more functionality for `dot` and `WordGraph`s by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/985
* Presentation: add missing checks functions by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/993
* presentation: add_commutes_rules with vector by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/995
* presentation: `to_gap_string` use the same gen. names by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/992
* Remove unnecessary [[nodiscard]] from tpp and cpp files by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/998
* Add `presentation::to_ace_string` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1000
* Deprecated presentation base by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/997
* Stephen facade by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/999
* Fix noexcept by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1001
* `ToddCoxeter` processing script handles more times by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1002
* [Feature] Presentation for the shifted plactic monoid by [\@jfjameslee] in 
https://github.com/libsemigroups/libsemigroups/pull/961
* Update vendored fmt to v12.1.0 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1005
* Support dynamic max-plus in `Konieczny` by [\@flsmith] in 
https://github.com/libsemigroups/libsemigroups/pull/967
* Major refactor of Knuth-Bendix including arbitrary reduction orderings by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1004
* Codex/add pre commit format hooks by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1007
* Add pre-push to default install by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1009
* Fix inline code for `operator""_p` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1011
* Knuth bendix search by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1008
* New names for reduction orders + fixes by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1006
* Fix RPO definition by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1016
* Alphabet by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1013
* Assert that the lhs of a rule is not empty when adding rules to a rewriting system by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1014
* Add `du_narendran_rusinowitch` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1010
* aho-corasick-impl: refactor `populate_node_indices_to_update` to be iterative by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1025
* RewritingSystem: Add `confluence_percentage` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1024
* knuth-bendix: move fwd-decl by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1027
* Update FreeBSD by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1030
* Orders using alphabets by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1029
* Add the wreath-product order by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1031
* Rewriting system stores an Order object by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1026
* Add `AGENTS.md` file by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1038
* knuth-bendix: add MAF test cases by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1036
* Rev orders by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1035
* Update AGENTS.md to enhance coding agent instructions by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1043
* Add colours for ToddCoxeter phases in the output graph by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1045
* Improvements to `is_terminating` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1021
* Add `to_human_readable_repr` overloads for structs/classes by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1050
* Remove the terms "shortlex" and "short-lex" from the comments + doc by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1048
* Refactor standardize by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1034
* presentation: fix `InversePresentation` setter chaining by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1058
* Deprecate superfluous overloads in `Presentation` by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1057
* CI: test newer GCC and Clang versions by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1062
* Deprecate more overloads in `presentation.hpp` by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1063
* Stephen dot improvements by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1054
* presentation: fix deprecation warnings by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1064
* Reuse detection of duplicates helpers by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1060
* Refactor alphabet validation by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1059
* Swap the meaning of `rpo_cmp` and `rev_rpo_cmp` ... again by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1056
* Correct validation boundaries and diagnostics by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1061
* Add maximum rewriting depth by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1044
* Presentation: fix normalization bug by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1069
* Split word graph hpp by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1068
* word-graph: fix some issues after file split by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1071
* Create the Gilman graph from the trie by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1046
* Resolve issue 1052-1 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1065
* doctests: add `ReportGuard` + fix by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1072
* General standardize by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1070
* tests: manage reporting in the test listener by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1074
* More word graph cleanups by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1076
* Split `word-range.*` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1075
* presentation: improve perf of `remove_trivial_rules` by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1078
* presentation: improve perf of replace_subword by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1079
* Add the Okada monoid presentation and share Temperley–Lieb construction by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1081
* docs: correct gilman_graph normal form description by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1083
* bipart: add checked in-place multiplication by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1082
* Add docs query CLI for agents by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1086
* Propagate Sims worker exceptions to the calling thread by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1087
* Fix Homebrew action reference in documentation CI by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1091
* Check generated documentation tests before pushing by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1090
* Check generated umbrella header before pushing by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1089
* make<WordGraphView> by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1093
* order: add missing `_no_checks` comparators by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1096
* Pop count: always use ll by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1097
* todd-coxeter: always reset forest valid and standard by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1098
* Add generic orders for WordRange by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1092
* CI: Add windows build by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1095
* knuth-bendix: remove TietzeExplorer by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1100
* Remove macOS-x86 CI job by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1103
* Fix `du-narendran-rusinowitch` overlap bug by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1104
* Use the configured Catch2 headers in tests by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1110
* Reject direct Catch2 includes in tests by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1111
* Add a presentation for the Grammic monoid by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1105
* build: fix ld warning by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1112
* ci: restore working Ubuntu runners and Alpine downloads by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1116
* docs: clarify Kambites to Presentation ownership and state by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1109
* ci: migrate Ubuntu jobs to ubuntu-latest and add Clang 23 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1117
* docs: keep the conversion table readable in dark mode by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1118
* Add `KnuthBendixIterator` by [\@Joseph-Edwards] in 
https://github.com/libsemigroups/libsemigroups/pull/1042
* Todd coxeter sub 1s reporting by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1128
* todd-coxeter: fix SettingsGuard by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1129
* Preserve unfinished Todd–Coxeter enumerations on copy and move by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1131
* Add presentation for the full domain partition monoid by [\@kpd-0] in 
https://github.com/libsemigroups/libsemigroups/pull/1114
* Fix NodeManagedGraph active-edge accounting by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1132
* ToddCoxeter simplify 1 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1135
* tests: update the listener to handle GENERATOR by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1136
* Todd coxeter simplify 2 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1138
* Todd coxeter simplify 3 by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1139
* obvinf: make Eigen allocation independent of compiler flags by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1140
* update-yggdrasil: stop patching removed version comment by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1144
* runner: clean up state when run_until throws by [\@jswent] in 
https://github.com/libsemigroups/libsemigroups/pull/1151
* Split presentation hpp by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1155
* Knuth bendix constructors by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1158
* Fix `KnuthBendixIterator` doc by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1161
* Fix presentation helper bugs by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1160
* rewriting-system: pass check template parameter thru reduction_order_… by [\@james-d-mitchell] in 
https://github.com/libsemigroups/libsemigroups/pull/1162

## v3.6.4 (released 11/12/2026)

This is another minor release mostly to include the fix in:

- runner: clean up state when run_until throws by [\@jswent] 
  https://github.com/libsemigroups/libsemigroups/pull/1151

## v3.6.3 (released 24/11/2026)

This is another minor release including a fix (backported from main).

## v3.6.2 (released 12/11/2026)

This is a minor release including a number of fixes (backported from main).
The principal reason for a release at this time is to include the fix in:

- make Eigen allocation independent of compiler flags by [\@jswent] 
  https://github.com/libsemigroups/libsemigroups/pull/1140

## v3.6.1 (released 17/05/2026)

In this release we include one minor fix for older versions of libc++ that
was introduced in v3.6.0:

- words: fix CTAD for older libc++ by [\@jswent] in
  https://github.com/libsemigroups/libsemigroups/pull/988

## v3.6.0 (released 15/05/2026)

This is a minor release with a number of improvements and new features:

- Fix overlapping cache keys by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/901
- Fix cong add gen pairs by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/918
- Feature: Added operators `<=` and `>=` for constants by [\@jfjameslee] in
  https://github.com/libsemigroups/libsemigroups/pull/909
- row dimension checking for compile-time matrices by [\@jfjameslee] in
  https://github.com/libsemigroups/libsemigroups/pull/930
- ci: update yggdrasil build recipe on release by [\@jswent] in
  https://github.com/libsemigroups/libsemigroups/pull/934
- Add max-plus implementation for Konieczny by [\@flsmith] in
  https://github.com/libsemigroups/libsemigroups/pull/857
- Fix catch includes in main by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/952
- Add Catalan monoid presentation example by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/946
- matrix: impl `product_inplace` with checks by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/954
- Split `matrix.hpp` into multiple files, out-of-line functions, and otherwise update by
  [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/955
- Make the "Defined in \*.hpp" statements consistent by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/956
- presentation-examples: add double Catalan monoid by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/957
- Doc: Update configuration for doxygen 1.16 and add missing doc by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/958
- ci: open pr to pybind11 with new version on release by [\@jswent] in
  https://github.com/libsemigroups/libsemigroups/pull/959
- Doc: add reference to Julia bindings by [\@jswent] in
  https://github.com/libsemigroups/libsemigroups/pull/965
- bitset: add tpp file by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/962
- Support an external copy of magic_enum by [\@orlitzky] in
  https://github.com/libsemigroups/libsemigroups/pull/969
- `try_detect_inverses` doesn't change presentation by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/972
- Add functions for working with commutators by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/973
- Fix weirdness in dark-mode by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/976
- Support an external catch library by [\@orlitzky] in
  https://github.com/libsemigroups/libsemigroups/pull/970
- Fix typo in `strategy` doc by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/979
- Add repology to install info by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/980
- Add parsing for commutators in `operator""_p` by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/977
- ToddCoxeter: throw if non-core strategy and run_for by [\@Joseph-Edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/978

## v3.5.5 (released 08/04/2026)

In this release a number of issues were resolved, and a couple of the third
party dependencies were updated to the latest versions.

- etc: update default vers. number in version-number.sh by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/940
- Eigen v5.0.1 by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/939
- cong: set the congruence report prefix in constructors by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/941
- Remove redundant 'already finished' reporting by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/942
- cong: resolve issue #943 by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/945
- Bump Catch2 -> v3.14.0 by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/947

## v3.5.4 (released 26/03/2026)

This is a minor release including some improvements to the build system, updating some third party dependencies (HPCombi v1.1.2), some compile warnings resolved, and some further argument checking for matrices introduced:

- row dimension checking for compile-time matrices by [\@jfjameslee] in https://github.com/libsemigroups/libsemigroups/pull/930
- Bump HPCombi -> v1.1.2 by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/928
- Fix compile warning [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/927
- build: generate `hpcombi.mk` file by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/926
- Add missing destructors by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/924

**Full Changelog**: https://github.com/libsemigroups/libsemigroups/compare/v3.5.3...v3.5.4

## v3.5.3 (released 16/03/2026)

This is a minor release fixing an issue in `Runner` (which would sometimes fail
to be `dead` after being `killed`, causing some computations to run
indefinitely).

## v3.5.2 (released 14/03/2026)

This a minor release including a couple of improvements, including:

- Resolve issue 907 by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/913
- Report fixes from Issue 907 by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/917
- Clarify one adapter by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/915
- path-iterators: suppress harmless compile warning by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/914

## v3.5.1 (released 25/02/2026)

This is a minor release to include a couple of improvements that mysteriously
disappeared from the last release. These are:

- `increase_degree_by` throws if the resultant degree would exceed the … by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/899
- bmat8: throw from one if dim too high + correct docs for random by
  [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/902

## v3.5.0 (released 23/02/2026)

This is a minor release with a number of minor improvements, and a substantial
change to `ToddCoxeter` (the helper function `perform_lookbehind`) has been
moved into `ToddCoxeter` and a number of variants have been added for running
lookaheads and behinds for an amount of time or until a nullary predicate
returns `true`.

## v3.4.0 (released 17/01/2026)

This is a minor release with a couple of improvements:

- rewriter: properly init `_state` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/879
- Update copyright by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/884
- Add to<Congruence>(congruence_kind, WordGraph) by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/880

## v3.3.0 (released 12/12/2025)

This is a minor release with a number of improvements and new features:

- Deprecate `report_every` by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/826
- to-presentation: move present. to present. back to present.hpp by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/828
- benchmarks: for Rewriters by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/829
- to-presentation: add ToddCoxeter, Stephen -> Presentation by [\@jswent] in https://github.com/libsemigroups/libsemigroups/pull/823
- Update `Forest` doc by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/831
- Forest add `max_label` helper by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/830
- Implement `to<WordGraph>` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/832
- forest: add validation by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/835
- Forest dot function by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/836
- Forest paths by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/837
- to-presentation: add Cong -> Presentation by [\@jswent] in https://github.com/libsemigroups/libsemigroups/pull/834
- Add word graph view and refactor word graph helper functions by [\@nadim-]241 in https://github.com/libsemigroups/libsemigroups/pull/722
- ranges: fix Random by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/838
- forest: fix off by 1 in exception by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/845
- forest: add `to_human_readable_repr` for `PathsFrom/ToRoots` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/847
- paths: add missing full stops by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/849
- Update `presentation::examples` references and docstrings by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/851
- hpcombi: bump version to 1.1.0 by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/854
- Refactor some transformations code to better support HPCombi in the python bindings by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/855
- hpcombi: fix inconsistencies by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/861
- hpcombi: bump version to 1.1.1 by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/862
- Initialise `p` in `throw_if_is_acyclic` by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/864
- Refactor and fix issues with Path iterators by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/865
- Add weighted shortlex by [\@jswent] in https://github.com/libsemigroups/libsemigroups/pull/839
- Add weighted lexicographical compare by [\@jswent] in https://github.com/libsemigroups/libsemigroups/pull/867
- Add "manual examples" to test file : 0.1.0 by [\@josh-dev-things] in https://github.com/libsemigroups/libsemigroups/pull/859
- Fix `recursive_path_compare` for empty strings by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/869

## New Contributors

- [\@nadim-]241 made their first contribution in https://github.com/libsemigroups/libsemigroups/pull/722
- [\@josh-dev-things] made their first contribution in https://github.com/libsemigroups/libsemigroups/pull/859

## v3.2.0 (released 30/09/2025)

This release contains a number of improvements, bug fixes, and a small number
of new features:

- Balance presentation by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/785
- `is_obviously_infinite(Kambites)` respects generating pairs by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/791
- Check `is_obviously_infinite` before running in `Congruence::number_of_classes` by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/790
- Bipartition benchmarks by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/759
- Add an option to compile with external backward by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/798
- Add CI jobs for OpenBSD and FreeBSD by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/799
- Use the latest version of backward by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/797
- Update the contributing guide by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/802
- Fix some issues in the doc by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/807
- Improve reporting for Todd-Coxeter by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/754
- todd-coxeter: fix bug in reduce by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/808
- todd-coxeter: fix some reporting issues by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/813
- word-graph: improve standardization performance by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/811
- todd-coxeter: fix typo in doc by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/818
- to-presentation: add Kambites -> Presentation by [\@jswent] in https://github.com/libsemigroups/libsemigroups/pull/812

## New Contributors

- [\@jswent] made their first contribution in https://github.com/libsemigroups/libsemigroups/pull/812

## v3.1.3 (released 12/08/2025)

This is a minor release that does the following:

- Add a `to_human_readable_repr` for the `Action` class by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/777
- Update the `to_human_readable_repr` of the `Congruence` class to be more
  consistent with the `KnuthBendix` and `ToddCoxeter` classes by
  [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/778
- Mark `IsBipartition`, `IsPBR`, `IsPresentation`, `IsInversePresentation` and
  `IsWordGraph` as deprecated, to be favoured by `is_specialization_of` by
  [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/771

## v3.1.2 (released 29/07/2025)

This is a minor release fixing some more issues that were introduced in v3.1.0.
Namely:

- Remove remaining occurrences of `std::basic_string<uint8_t>` by
  [\@joseph-edwards] in
  https://github.com/libsemigroups/libsemigroups/pull/772

## v3.1.1 (released 28/07/2025)

This is a minor release fixing some issues in the previous release. It is
currently only possible to construct `KnuthBendix` objects using presentations
with at most `128` generators. This is properly checked, and a meaningful
exception is thrown.

## v3.1.0 (released 19/07/2025)

This release contains a number of bugfixes, and other improvements. In
particular, the performance of the Todd-Coxeter and Knuth-Bendix algorithms has
been improved.

- Add presentation for the `abacus_jones_monoid` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/711
- Fix issue 557 by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/717
- Alphabetise Low Index menu section by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/719
- Throw if bad degree by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/723
- word-graph: group digits in WordGraph repr by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/725
- word-graph: fix last_node_on_path doc by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/727
- Fix transf corner cases by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/724
- Make `check_doxygen_line_breaks.py` compatible with Python 3.9 by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/728
- Fix greedy presentation issue by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/726
- action: fix add_seed issue by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/729
- Update doxygen-awesome by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/732
- build: properly set `FMT_HEADER_ONLY` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/733
- to: fix `to<Presentation>(kb)` by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/731
- Add more `Sims` benchmarks and improve benchmarking infrastructure by [\@reiniscirpons] in https://github.com/libsemigroups/libsemigroups/pull/715
- ToddCoxeter fixes by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/730
- Prevent bad accesses of empty containers by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/737
- exception: default visibility by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/736
- konieczny: reference returned by add_generator/s by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/738
- Fix return types by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/739
- Use group_digits in all to_human_readable_repr by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/741
- kbe: make it easier to use in python bindings by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/740
- Update my coordinates in README.md by \@dimpase in https://github.com/libsemigroups/libsemigroups/pull/742
- Update the v2 changelog for v2.7.4 by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/744
- Look behind by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/745
- todd-coxeter: doc fixes by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/746
- Todd coxeter redefine by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/747
- print: split into separate file by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/748
- multi-view: implement from MultiStringView by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/749
- Presentation updates by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/751
- Template `ToWord` by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/750
- Add AhoCorasickImpl with strong alphabet constraints by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/752
- Knuth bendix performance improvements by [\@james-d-mitchell] in https://github.com/libsemigroups/libsemigroups/pull/753
- Reorganise the doc by [\@Joseph-Edwards] in https://github.com/libsemigroups/libsemigroups/pull/755

## v3.0.3 (released 09/04/2025)

This is a minor release fixing some issues in the previous v3 releases. Namely:

- failure to compile with (the not yet released) gcc-15
  https://github.com/libsemigroups/libsemigroups/issues/557

## v3.0.2 (released 01/04/2025)

This is a minor release fixing some issues in the previous v3 releases. Namely:

- Fix issue in `SimsRefinerIdeals` by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/710
- Konieczny: fix typos in `to_human_readable_repr` by [\@james-d-mitchell] in
  https://github.com/libsemigroups/libsemigroups/pull/714

## v3.0.1 (released 26/03/2025)

This is a minor release to fix some issues in the last release, namely:

- the library version number was not updated to 3 (thanks to Jan Engelhardt for
  pointing this out);
- the include directories for `make install` were not correct (thanks to
  Antonio Rojas for pointing this out);
- the release archive contained an extra directory named
  `libsemigroups-3.0.0/libsemigroups-3.0.0` when unpacked under some
  circumstances, which prevented the conda feedstock from updating correctly;
- we made some minor improvements to the doc + `README.md`.

## v3.0.0 (released 21/03/2025)

This release includes a major refactor of the interfaces of the main
algorithms in `libsemigroups` with the view to making them easier to use,
more uniform, simpler, and more composable. The extent of the refactor means
that it is likely that code written using earlier versions of `libsemigroups`
will not compile.

Perhaps the biggest changes are:

- reporting during a computation has been greatly improved (both in its
  appearance and the mechanism used to ensure that feedback is produced at
  regular intervals);

- class interfaces were reduced in size, with member functions only calling
  other public member functions being moved into a helper namespace. Helper
  functions for `SomeThing` are in the namespace `some_thing`;

- most classes now use iterators exclusively in their interfaces (rather than
  \ref libsemigroups::word_type or `std::string` objects as in version 2);

- all of the classes and class templates for computing congruences over
  finitely presented semigroups and monoids (\ref congruence_group , \ref
  kambites_group, \ref knuth_bendix_group, \ref todd_coxeter_group,
  \ref libsemigroups::Sims1, \ref libsemigroups::Sims2, \ref libsemigroups::Stephen):
  - have a common set of constructors, primarily from \ref libsemigroups::Presentation objects;
  - can be instantiated with any type of words (usually \ref libsemigroups::word_type or
    `std::string`);
  - it is now possible to use \ref knuth_bendix_group to compute one-sided congruences;
  - it is now possible to use \ref todd_coxeter_group to compute monoid as well as
    semigroup presentations;
  - there is a variant of \ref knuth_bendix_group that uses a trie for rewriting;
  - a significant amount of functionality has been added to \ref
    libsemigroups::Sims1 (for one-sided low index congruences), and \ref
    libsemigroups::Sims2 (for two-sided low index congruences) has also been
    added.
  - the class template \ref libsemigroups::InversePresentation for finitely
    presented inverse semigroups and monoids was introduced, and can be used as
    the input to \ref libsemigroups::Stephen, which, in this case, implements
    Stephen's procedure for inverse semigroups.

- the enum \ref libsemigroups::congruence_kind used to contain three values
  `left`, `right`, and `twosided`. Essentially every algorithm in the library for
  computing `left` congruences simply reversed the relations in the input
  presentation. However, the output was not "reversed", which led to some
  inconsistencies and opportunities for confusion. As a consequence, there are
  only two values in \ref libsemigroups::congruence_kind `onesided` and
  `twosided`, where `onesided` always means right. Left congruences can be
  computed as right congruences of the dual semigroup or monoid;

- the class `ActionDigraph` has been renamed `WordGraph` for consistency with
  the mathematical literature;

- some functionality that used to be in `ActionDigraph` has been move
  into the classes \ref libsemigroups::Gabow and \ref libsemigroups::Paths for ease
  of use;

- the class \ref libsemigroups::Dot facilitates the creation and rendering of
  graph descriptions in the DOT language of the Graphviz graph drawing software;

- every constructor of every class in `libsemigroups` (except the copy/move
  constructor and the copy/move assignment operators) has a corresponding `init`
  function. These functions put the object into the same state as if they had
  been newly constructed, but they do not necessarily relinquish any memory allocated;

- throughout the library, functions with the suffix `_no_checks` do not check
  their arguments are valid; while those without this suffix will throw an
  exception if their arguments are invalid;

- conversion from one `libsemigroups` type to another is now exclusively via
  the function template \ref to_group "to". Previously, these were entangled in
  some classes;

- many constructors for classes where it is expected that many instances will
  be created (such as \ref libsemigroups::Transf, for example) do not perform any
  checks on their arguments. Alternative versions of these constructors, that
  do perform checks, are available using the \ref make_group "make" function.
  The \ref make_group "make" function also provides some alternate convenience
  constructors that only use the public member functions of the underlying
  class;

- the documentation is now generated solely by [Doxygen] and
  [doxygen-awesome-css];

- compiling with [fmt](https://github.com/fmtlib/fmt) enabled is now required;

- `libsemigroups` now vendors and uses copies of:
  - [magic_enum](https://github.com/Neargye/magic_enum) for static reflection for
    enums;
  - [rx-ranges](https://github.com/simonask/rx-ranges) the minimalist ranges
    library for C++17;

- some configuration flags have been withdrawn (`--enable-stats` and
  `--enable-verbose`);

- range objects are used fairly extensively throughout the library.

`libsemigroups` has been updated to use C++17 (from C++14), and some
simplifications were made as a consequence. The documentation has been
improved, some deprecated (or now unnecessary) functionality was removed.

[doxygen]: https://www.doxygen.nl
[doxygen-awesome-css]: https://github.com/jothepro/doxygen-awesome-css
[\@james-d-mitchell]: https://github.com/james-d-mitchell
[\@joseph-edwards]: https://github.com/joseph-edwards
[\@reiniscirpons]: https://github.com/reiniscirpons
