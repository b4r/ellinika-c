#!/usr/bin/env python3
"""Shared C-edition profile metadata for Ελληνικά-C build generators.

This is intentionally small and factual. It does not claim that a compiler's
compatibility switch is a standards certification; generators use ``kind`` and
``compiler_exact`` to label that distinction explicitly.
"""
from __future__ import annotations

import re

PROFILES = (
    {
        'key': 'knr', 'label': 'K&R', 'rank': 90, 'published': True,
        'kind': 'historical-dialect', 'compiler_mode': 'gnu89',
        'compiler_exact': False,
        'note': 'Pre-standard historical C. GNU89 is only a compatibility backend, not a K&R standards mode.',
    },
    {
        'key': 'c89', 'label': 'C89', 'rank': 90, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c89',
        'compiler_exact': True,
        'note': 'ANSI X3.159-1989. C89 and ISO C90 describe substantially the same standardized language.',
    },
    {
        'key': 'c90', 'label': 'C90', 'rank': 90, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c90',
        'compiler_exact': True,
        'note': 'ISO/IEC 9899:1990, the ISO adoption of ANSI C89.',
    },
    {
        'key': 'c95', 'label': 'C95', 'rank': 95, 'published': True,
        'kind': 'published-amendment', 'compiler_mode': 'iso9899:199409',
        'compiler_exact': True,
        'note': 'C90 plus Amendment 1 (1995), including expanded wide/multibyte character support.',
    },
    {
        'key': 'c99', 'label': 'C99', 'rank': 99, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c99',
        'compiler_exact': True,
        'note': 'ISO/IEC 9899:1999, a major language and library revision.',
    },
    {
        'key': 'c11', 'label': 'C11', 'rank': 111, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c11',
        'compiler_exact': True,
        'note': 'ISO/IEC 9899:2011.',
    },
    {
        'key': 'c17', 'label': 'C17', 'rank': 117, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c17',
        'compiler_exact': True,
        'note': 'ISO/IEC 9899:2018, primarily a defect-correction revision.',
    },
    {
        'key': 'c23', 'label': 'C23', 'rank': 123, 'published': True,
        'kind': 'published-standard', 'compiler_mode': 'c23',
        'compiler_exact': True,
        'note': 'ISO/IEC 9899:2024, developed under the C23 name.',
    },
    {
        'key': 'c2y', 'label': 'C2y', 'rank': 200, 'published': False,
        'kind': 'draft-work-in-progress', 'compiler_mode': 'c2y',
        'compiler_exact': False,
        'note': 'Next-revision draft profile. It is deliberately labelled work-in-progress and may change.',
    },
)

PROFILE_BY_KEY = {p['key']: p for p in PROFILES}
STANDARD_KEYS = tuple(p['key'] for p in PROFILES)
PUBLISHED_KEYS = tuple(p['key'] for p in PROFILES if p['published'])

def profile_extension(key: str) -> str:
    return 'ellinika.c' if key == 'c23' else f'ellinika-{key}.c'

def profile_label(key: str) -> str:
    return PROFILE_BY_KEY[key]['label']

def profile_rank(key: str) -> int:
    return int(PROFILE_BY_KEY[key]['rank'])

def standard_rank_text(text: str | None) -> int:
    if not text:
        return 0
    for token, rank in (
        ('C90', 90), ('C95', 95), ('C99', 99), ('C11', 111),
        ('C17', 117), ('C23', 123), ('C2y', 200),
    ):
        if token in text:
            return rank
    return 0

def entry_unavailable(entry: dict, key: str) -> bool:
    rank = standard_rank_text(str(entry.get('standard', '')))
    return bool(rank and rank > profile_rank(key))

def lifecycle_text(entry: dict) -> str:
    return ' '.join(str(entry.get(k, '')) for k in (
        'standard', 'warning_el', 'notes_el', 'summary_el', 'summary_en'
    )).casefold()

def lifecycle_has(entry: dict, status: str, standard: str) -> bool:
    text = lifecycle_text(entry)
    std = standard.casefold()
    status = status.casefold()
    patterns = [
        rf'{re.escape(status)}\s+(?:στο\s+|στην\s+|από\s+|in\s+|from\s+|header\s+)?{re.escape(std)}\b',
        rf'{re.escape(std)}\s+(?:is\s+|είναι\s+)?{re.escape(status)}\b',
    ]
    return any(re.search(p, text) for p in patterns)

def lifecycle_for(aliases: list[dict], key: str) -> dict[str, list[str]]:
    # C2y inherits every known C23 lifecycle state until the project has
    # draft-specific catalog entries. No speculative C2y removals are made.
    life_key = 'c23' if key == 'c2y' else key
    deprecated = []
    removed = []
    if life_key in {'c17', 'c23'}:
        deprecated = [e['greek'] for e in aliases if lifecycle_has(e, 'deprecated', life_key)]
    if life_key == 'c23':
        removed = [e['greek'] for e in aliases if lifecycle_has(e, 'removed', 'c23')]
    unavailable = [e['greek'] for e in aliases if entry_unavailable(e, key)]
    k = str.casefold
    return {
        'deprecated': sorted(set(deprecated), key=k),
        'removed': sorted(set(removed), key=k),
        'unavailable': sorted(set(unavailable), key=k),
    }
