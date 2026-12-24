"""This file contains functions that can be used to generate a variety of
dataframes related to json timing data.
"""

import json
from pathlib import Path
import pandas as pd
from .process_data import join_means
import gzip


# TODO return type
def read_json_file(file_name: str):
    """Read a json file or json.gz file and return its contents."""

    if file_name.endswith(".gz"):
        with gzip.open(file_name) as f:
            return json.load(f)
    else:
        with open(file_name, encoding="utf-8") as f:
            return json.load(f)


def to_time_records(file_name, restrict=None):
    """Returns a list of tuples of the form (command, runner, time)

    Note that each command will likely have been run multiple times, so the same
    command will appear more than once
    """
    records = []
    data = read_json_file(file_name)
    for record in data["results"]:
        current_command = record["command"]
        # Only store commands specified in restrict (provided restrict is specified)
        if restrict is not None and current_command not in restrict:
            continue
        if data.get("schema_version") == 2:
            times = (m["time_wall_clock"]["value"] for m in record["measurements"])
        else:
            times = record["times"]
        for time in times:
            records.append((current_command, Path(file_name).stem, time))
    return records


def to_df(file_name):
    """Return wall-clock timing statistics indexed by test command."""
    data = read_json_file(file_name)
    records = data["results"]
    if data.get("schema_version") == 2:
        records = [
            {"command": r["command"], **r["summary"]["time_wall_clock"]}
            for r in records
        ]
    return pd.DataFrame(records).set_index("command")


def to_all_times_df(*file_names, restrict=None):
    """Returns a DataFrame where each record has the form
    (run_name, command, time)
    """
    records = []
    for f in file_names:
        records += to_time_records(f, restrict=restrict)
    return pd.DataFrame(records, columns=["command", "runner", "time"]).set_index(
        "command"
    )


def to_mean_time_comparison_df(base_file_name, *comparison_file_names, columns=None):
    """Returns a DataFrame with columns
    (base_mean_time, base_stddev, comparison_mean_time_1, comparison_mean_time_2, ...),
    and each record corresponds to a test that was run in base_file
    """
    base_time_df = to_df(base_file_name)
    comparison_dfs = (to_df(f) for f in comparison_file_names)

    if columns is None:
        columns = [Path(f).stem for f in [base_file_name] + list(comparison_file_names)]
    return join_means(base_time_df, *comparison_dfs, names=columns)
