import json
import tqdm
import argparse
import subprocess
import numpy as np


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('executable', type=str)
    parser.add_argument('-N'        , type=int, default=1_000_000)
    parser.add_argument('-nsamples' , type=int, default=100)
    parser.add_argument('-shuffle', action='store_true')

    args       = parser.parse_args()
    executable = args.executable
    N          = args.N
    nsamples   = args.nsamples
    shuffle    = args.shuffle

    number_of_updates = np.linspace(1, N, nsamples)
    loop_divisions = np.floor(N / number_of_updates)
    assert(len(loop_divisions) == nsamples)

    if args.shuffle:
        np.random.shuffle(loop_divisions)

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

    print(','.join(csv.keys()))
    columns = [csv[label] for label in csv.keys()]
    for row in zip(*columns):
        print(
            ','.join(
                '' if val is None else f'{val}'
                for val in row
            )
        )

