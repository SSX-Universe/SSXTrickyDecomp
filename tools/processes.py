"""Shares the work of a check among several processes.

results(function, items) yields function(item) for every item, in the order of the items, whatever process was first. JOBS=<n>
sets how many processes work at once (default 2, as in tools/verify_change.sh: other worktrees run too). With 1 there is no
other process. An exception in one of them, or its sudden end, is raised here: no result is ever left out.
"""
import concurrent.futures, multiprocessing, os

work = None         # (function, items) of the call that runs


def result(i):
    function, items = work
    return function(items[i])


def results(function, items):
    global work
    work = function, list(items)
    count = len(work[1])
    jobs = min(int(os.environ.get("JOBS") or 2), count)
    if jobs < 2:
        yield from map(result, range(count))
        return
    # fork: the processes start with what is loaded already, the function and the items too, and share its memory.
    with concurrent.futures.ProcessPoolExecutor(jobs, multiprocessing.get_context("fork")) as pool:
        try:
            yield from pool.map(result, range(count))
        except BaseException:
            pool.shutdown(cancel_futures=True)
            raise
