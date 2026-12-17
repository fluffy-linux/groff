#!/bin/sh
#
# Copyright 2026 Free Software Foundation, Inc.
#
# This file is part of mm, a reimplementation of the Documenter's
# Workbench (DWB) troff memorandum macro package for use with GNU troff.
#
# groff is free software; you can redistribute it and/or modify it under
# the terms of the GNU General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your
# option) any later version.
#
# groff is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
# for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <http://www.gnu.org/licenses/>.

groff="${abs_top_builddir:-.}/test-groff"

# Regression-test Savannah #69076.
#
# Based on a reproducer by John Marshall.

input='.
.P
.ec @
We call this document @*[lq]Fred\*[rq],
.ec
named for the song.
.VL 12 4 1
.LI TAG1
Check out the live performance by
Holdsworth, Pasqua, Haslip, and Wackerman.
.LI TAG2
Find it on the album
.I "Blues for Tony".
.'

output=$(printf '%s\n' "$input" | "$groff" -mm -T utf8 | sed '/^$/d')
echo "$output"
echo "$output" | grep -q Wackerman

# vim:set autoindent expandtab shiftwidth=4 tabstop=4 textwidth=72:
