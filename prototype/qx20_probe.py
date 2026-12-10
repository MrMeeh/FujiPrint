#!/usr/bin/env python3
"""Experimental read-only QX20 diagnostics; no print or firmware commands."""
import argparse
import socket
import struct

# Wire layout reference: Neige-Neige/loveletter-qx20 (MIT).
PORT = 8609
IP = '192.168.0.1'
HEADER = struct.Struct('>4sBBHHHI')


def frame(cmd, pid, body=b'', kind=1):
    return HEADER.pack(b'CPNP', kind, cmd, 0, pid, 0, len(body)) + body


def response(data, cmd, pid):
    if len(data) < HEADER.size:
        raise ValueError('truncated header')
    magic, kind, code, result, seq, session, size = HEADER.unpack_from(data)
    if (magic, kind, code, result, seq) != (b'CPNP', 0x81, cmd, 0, pid):
        raise ValueError('unexpected response header')
    if size != len(data) - HEADER.size:
        raise ValueError('invalid body length')
    return data[HEADER.size:]


def status(body):
    if len(body) < 512:
        raise ValueError('short status body')
    return {'paper_raw': body[2], 'ink_raw': body[3],
            'error_raw': int.from_bytes(body[68:72], 'little'),
            'image_bounds_raw': struct.unpack_from('<4H', body, 132)}


def self_test():
    assert frame(0x30, 1, bytes(4)).hex() == '43504e5001300000000100000000000400000000'
    assert frame(0x20, 2).hex() == '43504e50012000000002000000000000'
    body = bytearray(512)
    body[2:4] = bytes([3, 4])
    struct.pack_into('<I', body, 68, 17)
    struct.pack_into('<4H', body, 132, 64, 64, 30000, 30000)
    good = frame(0x20, 2, body, kind=0x81)
    assert status(response(good, 0x20, 2)) == dict(paper_raw=3, ink_raw=4, error_raw=17, image_bounds_raw=(64, 64, 30000, 30000))
    bad = [good[:15], good[:-1], good + b'x', b'XXXX' + good[4:], frame(0x30, 2, body, kind=0x81), frame(0x20, 3, body, kind=0x81), frame(0x20, 2, body)]
    for packet in bad:
        try:
            response(packet, 0x20, 2)
        except ValueError:
            continue
        raise AssertionError('malformed packet accepted')
    try:
        status(bytes(511))
    except ValueError:
        pass
    else:
        raise AssertionError('short status accepted')
    print('PASS: 3 positive checks, 8 rejection cases; no network traffic')


def probe():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.settimeout(3)
        sock.bind(('', PORT))
        sock.connect((IP, PORT))
        sock.send(frame(0x30, 1, bytes(4)))
        identity = response(sock.recv(4096), 0x30, 1)
        print('Discovery response:', ''.join(chr(b) for b in identity if 32 <= b < 127))
        sock.send(frame(0x20, 2))
        print('Status:', status(response(sock.recv(4096), 0x20, 2)))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--probe', action='store_true', help='send discovery/status only to owned QX20 on its Wi-Fi network')
    args = parser.parse_args()
    if args.probe:
        try:
            probe()
        except (OSError, ValueError) as exc:
            parser.exit(1, f'Probe stopped: {exc}\n')
    else:
        self_test()
