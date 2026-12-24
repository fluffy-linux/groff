/* Copyright 1989-2020 Free Software Foundation, Inc.

Written by James Clark (jjc@jclark.com)

This file is part of groff, the GNU roff typesetting system.

groff is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation, either version 3 of the License, or
(at your option) any later version.

groff is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>. */

class search_item;
class search_item_iterator;

class search_list {
public:
  search_list();
  ~search_list();
  void add_file(const char *, int = 0);
  int nfiles() const;
private:
  search_item *list;
  int niterators;
  int next_fid;
  friend class search_list_iterator;
};

class bmpattern;

class linear_searcher {
  const char *ignore_fields;
  int truncate_len;
  bmpattern **keys;
  int nkeys;
  const char *search_and_check(const bmpattern *,
			       const char * /* buf */,
			       const char * /* bufend */,
			       const char ** = 0 /* nullptr */)
    const;
  // TODO: boolify
  int check_match(const char * /* buf */, const char * /* bufend */,
		  const char * /* match */, int,
		  const char ** /* cont */, const char ** /* start */)
    const;
public:
  linear_searcher(const char * /* query */, int /* query_len */,
		  const char * /* ign */, int /* trunc */);
  ~linear_searcher();
  // TODO: boolify
  int search(const char * /* buf */, const char * /* bufend */,
	     const char **, size_t *) const;
};

class search_list_iterator {
  search_list *list;
  search_item *ptr;
  search_item_iterator *iter;
  char *query; // to be freed with free()
  linear_searcher searcher;
public:
  search_list_iterator(search_list *, const char *);
  ~search_list_iterator();
  // TODO: boolify
  int next(const char **, size_t *, reference_id * = 0 /* nullptr */);
};

class search_item {
protected:
  char *name; // to be freed with free()
  int filename_id;
public:
  search_item *next;
  search_item(const char *, int);
  virtual search_item_iterator *make_search_item_iterator(const char *)
    = 0;
  virtual ~search_item();
  // TODO: boolify
  int is_named(const char *) const;
  virtual int next_filename_id() const;
};

class search_item_iterator {
  char shut_g_plus_plus_up;
public:
  virtual ~search_item_iterator();
  // TODO: boolify
  virtual int next(const linear_searcher &, const char **, size_t *,
		   reference_id *) = 0;
};

search_item *make_index_search_item(const char *, int);
search_item *make_linear_search_item(int /* fd */, const char *,
				     int /* fid */);

extern int linear_truncate_len;
extern const char *linear_ignore_fields;
extern bool do_verify;

// Local Variables:
// fill-column: 72
// mode: C++
// End:
// vim: set cindent noexpandtab shiftwidth=2 textwidth=72:
