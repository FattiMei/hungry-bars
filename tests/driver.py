import json
import tqdm
import argparse
import subprocess
import numpy as np


if __name__ == '__main__':
    parser = argparse.ArgumentParser(
        prog='driver',
        description='runs the data collection and prints results to stdout'
    )
    parser.add_argument('executable', type=str)
    parser.add_argument('-N'        , type=int, default=1_000_000)
    parser.add_argument('-nsamples' , type=int, default=100)
    parser.add_argument('-shuffle', action='store_true')

    args       = parser.parse_args()
    executable = args.executable
    N          = args.N
    nsamples   = args.nsamples
    shuffle    = args.shuffle

    # the generation of loop divisions is critical
    # I need to generate k such that floor(N/k) is uniformely
    # distributed in the set { floor(N/m) for m in range(1,N+2) }
    divisors = np.arange(1, N+2)
    logic_evaluations = np.floor(N / divisors)
    _, divisors_indices = np.unique(logic_evaluations, return_index=True)
    loop_divisions_candidates = divisors[divisors_indices]
    loop_divisions = np.random.choice(loop_divisions_candidates, size=nsamples)

    if not args.shuffle:
        loop_divisions = np.sort(loop_divisions)[::-1]
    assert(len(loop_divisions) == nsamples)

    decoder = json.JSONDecoder()
    csv = {}

    for i in tqdm.trange(nsamples):
        res = subprocess.run(
            [executable, f'{N}', f'{loop_divisions[i]}'],
            capture_output=True,
            check=True,
        )

        # this should be a JSON
        output = res.stdout.decode()
        assert(type(output) == str)
        structured_out = decoder.decode(output)

        for (label,val) in structured_out.items():
            if label not in csv:
                # use a list of None to identify missing values
                csv[label] = [None]*nsamples

            csv[label][i] = val

    columns = [csv[label] for label in csv.keys()]

    print(','.join(csv.keys()))
    for row in zip(*columns):
        print(
            ','.join(
                '' if val is None else f'{val}'
                for val in row
            )
        )

