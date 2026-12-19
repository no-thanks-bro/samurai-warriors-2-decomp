#!/usr/bin/env python3
"""Wrap versions of a --variants file in every optimizer pragma (batch 139; the sweep of
batch 138 as a tool for one function - the last try before parking, docs/guide/idioms.md "The pragma
sweep and `const` tables").

    tools/dk.sh python3 tools/pragma_variants.py V.c [NAME ...] -o OUT.c [--set core|all]
    tools/dk.sh python3 tools/mwcc_try.py src/<Unit>.c --variants OUT.c [--timeout 60]

(batch 221) A version that does not finish compiling within mwcc_try's --timeout (default
120 s) is killed and printed as one `TIMEOUT` line; the other versions still get their lines.
With --set all, a shorter --timeout (30-60 s) keeps one slow pragma from holding the run.

Reads the variants file V.c (shared head, `//@` tag, `//== NAME` versions), takes the named
versions (default: all of them) and writes OUT.c with each version once plain and once per
pragma setting, wrapped as

    #pragma push
    #pragma <name> <non-default value>
    <the version>
    #pragma pop

(version names `<NAME>` and `<NAME>__<pragma>`). --set core = the 12 settings that matched
or moved functions most often, all (default) = the 58 of batch 138 minus `peephole off`
(never used in the build, docs/guide/vu0.md). A matched version keeps its two pragma lines and gets a
comment saying that a pragma matched it. The settings are each pragma's non-default value at
the build's flags (batch 138 read them with `#if __option(name)`).
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mwcc_try import split_variants  # noqa: E402

CORE = [
    ("opt_dead_assignments", "off"), ("opt_dead_code", "off"), ("opt_lifetimes", "off"),
    ("opt_loop_invariants", "off"), ("opt_propagation", "off"), ("opt_common_subs", "off"),
    ("opt_strength_reduction", "off"), ("opt_unroll_loops", "off"), ("schedule", "off"),
    ("opt_rebuildconditionals", "off"), ("opt_optimizecontrolflow", "off"),
    ("opt_arithtransformation", "off"),
]
EXTRA = [
    ("opt_rotateloops", "off"), ("opt_repositioncode", "on"),
    ("opt_strength_reduction_strict", "off"), ("opt_findoptimalunrollfactor", "off"),
    ("opt_vectorize_loops", "off"), ("opt_rebuildlogicals", "off"),
    ("opt_addtogetherconstantpartsoftreeexpressions", "off"),
    ("opt_collapselogicalselectionintobittest", "off"), ("opt_convertfpconsts", "off"),
    ("opt_createvectortemps", "off"), ("opt_decomposeaggregates", "off"), ("opt_foldconstants", "off"),
    ("opt_intrinsicfunctioncallscanhavesideeffects", "off"), ("opt_moveinvariantsinaddressexpr", "off"),
    ("opt_movepostops", "off"), ("opt_optimizenonregaccess", "off"),
    ("opt_propagatemultiplydivideassignments", "off"), ("opt_pulloutconstants", "off"),
    ("opt_recomposeaggregates", "off"), ("opt_removeemptyloops", "off"), ("opt_scalarize", "off"),
    ("opt_scalarizebitfields", "off"), ("opt_scalarizeliveranges", "off"),
    ("opt_treetransformation", "off"), ("opt_unpromotemultipliestochartype", "off"),
    ("opt_unrollpostloop", "off"),
    ("opt_returnloopdepthinstatementvalue", "on"), ("opt_reverseloops", "on"),
    ("opt_serializeassignments", "on"), ("opt_unpromotetypes", "on"),
    ("opt_unpromoteenumtointconversions", "on"), ("opt_useexpressioncostswhenlinearizingassignments", "on"),
    ("opt_rearrangemultiplesubscripts", "on"), ("opt_propagateequivalentscalartypes", "on"),
    ("opt_markcounterloops", "on"), ("opt_markvariablecounterloops", "on"), ("opt_marknonregtemps", "on"),
    ("opt_defineargorder", "on"), ("opt_docrossconversionofinductionreference", "on"),
    ("opt_dospecialmultiplyunpromotion", "on"), ("opt_branchlessexpensivethandiv", "on"),
    ("opt_addgotounrolledlooptest", "on"), ("opt_constnonchanging", "on"), ("optimize_for_size", "on"),
    ("opt_intelcompareoplinearizationhack", "on"),
]


def short(name):
    return name[4:] if name.startswith("opt_") else name


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("variants")
    ap.add_argument("names", nargs="*")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--set", choices=("core", "all"), default="all")
    a = ap.parse_args()
    prefix, tag, vs = split_variants(a.variants)
    if a.names:
        known = dict(vs)
        missing = [n for n in a.names if n not in known]
        if missing:
            sys.exit("no version %s in %s" % (", ".join(missing), a.variants))
        vs = [(n, known[n]) for n in a.names]
    prags = CORE + (EXTRA if a.set == "all" else [])
    out = [prefix.rstrip("\n") + "\n" if prefix.strip() else ""]
    if tag:
        out.append("//@ %s %#x\n" % tag)
    for name, body in vs:
        body = body.rstrip("\n") + "\n"
        out.append("//== %s\n%s" % (name, body))
        for p, v in prags:
            out.append("//== %s__%s\n#pragma push\n#pragma %s %s\n%s#pragma pop\n"
                       % (name, short(p), p, v, body))
    open(a.out, "w", encoding="latin-1", newline="\n").write("".join(out))
    print("%s: %d versions (%d x %d pragmas + plain)" % (a.out, len(vs) * (len(prags) + 1),
                                                         len(vs), len(prags)))


if __name__ == "__main__":
    main()
