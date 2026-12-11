import pandas as pd
import statsmodels.api as sm
import argparse


# these are the column names of the dataset
# I know this is coupling...
MONITOR_UPDATES = 'monitor_updates'
TOTAL_TIME_S    = 'total_time_s'
ENERGY_JOULES   = 'energy_joules'


def is_valid_csv(csv: pd.DataFrame) -> bool:
    columns = csv.columns
    has_monitor_updates = MONITOR_UPDATES in columns
    has_total_time = TOTAL_TIME_S in columns

    return has_monitor_updates and has_total_time


if __name__ == '__main__':
    parser = argparse.ArgumentParser(
        prog='get_overhead',
        description='retrieves monitor overhead from csv file'
    )
    parser.add_argument('csv', type=str)

    args = parser.parse_args()
    csv_file = args.csv

    # the csv may not have the columns I need
    csv = pd.read_csv(csv_file)
    if not is_valid_csv(csv):
        print("This csv is not valid... quitting")
        exit(1)

    # runtime fitting, every dataset has those
    X = sm.add_constant(csv[MONITOR_UPDATES])
    y = csv[TOTAL_TIME_S]
    mod = sm.OLS(y, X)
    res = mod.fit()
    overhead = res.params[MONITOR_UPDATES]
    print(f'Overhead per invocation: {overhead: .3g} seconds')

    if ENERGY_JOULES in csv.columns:
        y = csv[ENERGY_JOULES]
        mod = sm.OLS(y, X)
        res = mod.fit()
        energy_per_invocation = res.params[MONITOR_UPDATES]
        print(f'Energy per invocation: {energy_per_invocation: .3g} joules')

