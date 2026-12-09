"""Regression checks for statistics and validation; synthetic fixtures are not benchmarks."""
import csv
import tempfile
import unittest
from pathlib import Path

import phan_tich


def sample(**changes):
    row = dict(block='a2_sync', task='a2', mode='serial', n=100, p=1, d=2, k=2,
               init='kpp', seed=42, max_iters=80, cpus=0, schedule='static', chunk=0,
               threads=1, iterations=4, converged=1, final_empty=0, rep=1,
               compute_ms=10., total_ms=15., score=100., prepare_ms=1., io_ms=0.,
               runtime_ms=0., init_ms=1., assign_ms=6., update_ms=2.)
    return dict(row, **changes)


class AnalysisTests(unittest.TestCase):
    def test_inclusive_and_single(self):
        self.assertEqual(phan_tich.spread([9, 1, 5, 3, 7]),
                         dict(median=5, q1=3, q3=7, min=1, max=9))
        self.assertEqual(phan_tich.spread([2])['q1'], 2)
        self.assertEqual(phan_tich.spread([1, 5])['q3'], 4)

    def test_baseline_and_formulas(self):
        base = sample()
        parallel = sample(mode='local', p=2, threads=2, compute_ms=4., total_ms=10.)
        s = phan_tich.summarize([base, parallel])[1]
        self.assertEqual(s['speedup_compute'], 2.5)
        self.assertEqual(s['efficiency_compute'], 1.25)
        self.assertEqual(s['speedup_total'], 1.5)
        self.assertAlmostEqual(s['karp_flatt'], -.2)
        for key, value in [('block', 'a2_scale'), ('seed', 43), ('cpus', 2), ('max_iters', 400)]:
            s = phan_tich.summarize([dict(base, **{key: value}), parallel])[1]
            self.assertEqual(s['same_as_serial'], '')
            self.assertEqual(s['speedup_compute'], '')

    def test_one_bad_repeat_not_hidden(self):
        rows = [sample(rep=i) for i in range(1, 6)]
        rows += [sample(mode='local', p=2, threads=2, rep=i) for i in range(1, 6)]
        for field, wrong in [('score', 200.), ('iterations', 5), ('converged', 0)]:
            altered = [dict(r) for r in rows]
            altered[-1][field] = wrong
            self.assertEqual(phan_tich.summarize(altered)[1]['same_as_serial'], 0)
        rows[0]['iterations'] = 5
        self.assertEqual(phan_tich.summarize(rows)[1]['same_as_serial'], '')

    def test_zero_timing(self):
        s = phan_tich.summarize([sample(compute_ms=0, total_ms=0)])[0]
        self.assertEqual(s['speedup_compute'], '')
        self.assertEqual(s['speedup_total'], '')

    def test_input_errors(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'raw.csv'
            with self.assertRaises(OSError):
                phan_tich.load(path)
            for content in ['', 'mode\nserial\n']:
                path.write_text(content)
                with self.assertRaises(ValueError):
                    phan_tich.load(path)
            for field, value in [('compute_ms', 'nan'), ('total_ms', -1), ('p', 'bad'), ('threads', 2)]:
                row = sample(**{field: value})
                with path.open('w', newline='') as file:
                    writer = csv.DictWriter(file, fieldnames=row)
                    writer.writeheader()
                    writer.writerow(row)
                with self.assertRaises(ValueError):
                    phan_tich.load(path)


if __name__ == '__main__':
    unittest.main()
