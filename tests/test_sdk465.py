import hashlib
import unittest

import pylzma


class SDK465Tests(unittest.TestCase):
    def test_sdk_identity(self):
        self.assertEqual(pylzma.SDK_VERSION, "4.65")
        self.assertEqual(pylzma.ENCODER_SDK_DATE, "2009-02-03")

    def test_roundtrip(self):
        data = (b"ToHeart2 DX PLUS legacy LZMA SDK 4.65\n" * 257) + bytes(range(256))
        packed = pylzma.compress(
            data,
            dictionary=13,
            fastBytes=32,
            literalContextBits=3,
            literalPosBits=0,
            posBits=2,
            algorithm=1,
            eos=1,
            multithreading=0,
        )
        self.assertEqual(len(packed), 319)
        self.assertEqual(
            hashlib.sha256(packed).hexdigest(),
            "39baab07ad34de09dcfc818658aec23aa6566baaca14c64fc0e055efa024dde4",
        )
        self.assertEqual(pylzma.decompress(packed), data)

    def test_compressfile_matches_compress(self):
        data = b"compressfile-sdk465" * 1024
        options = dict(dictionary=13, fastBytes=32, algorithm=1, eos=1, multithreading=0)
        expected = pylzma.compress(data, **options)
        stream = pylzma.compressfile(data, **options)
        self.assertEqual(stream.read(), expected)

    def test_algorithm_1_and_2_are_identical(self):
        data = b"abcabcabcabc" * 1000
        common = dict(dictionary=13, fastBytes=32, literalContextBits=3,
                      literalPosBits=0, posBits=2, eos=0, multithreading=0)
        self.assertEqual(
            pylzma.compress(data, algorithm=1, **common),
            pylzma.compress(data, algorithm=2, **common),
        )


if __name__ == "__main__":
    unittest.main()
