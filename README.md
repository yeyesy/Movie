# Movie Recommender

This project is a C++ movie recommendation system built around the course milestones.
It loads movies, users, and ratings from CSV files, calculates user similarity, recommends movies, and includes a small SQL export feature for the database lecture.

## Build And Run

```bash
make
./main
```

Clean generated files:

```bash
make clean
```

## Project Structure

```text
include/        Header files
src/            C++ implementation files
data/           CSV data files
test_materials/ Demo input and test guide
Makefile        Build script
```

## Course Checklist

| Course topic | Code location | What is implemented |
| --- | --- | --- |
| Week 4 vector | `MovieManager`, `UserManager`, `RatingManager` | Stores objects in `std::vector` |
| Week 6 operator overloading and sort | `Movie`, `MovieManager::showMoviesSortedByRating()` | Uses `operator<` and `std::sort` |
| Week 7 inheritance | `BaseManager`, manager classes | Common file I/O interface with `override` |
| Week 9 CSV file I/O | `loadFromFile()`, `saveToFile()` | Loads and saves `movies.csv`, `users.csv`, `ratings.csv` |
| Week 10 similarity | `SimilarityCalculator` | Calculates similarity from common rated movies |
| Week 11 recommender | `Recommender` | Finds similar users and recommends unwatched movies |
| Week 12 exception and refactoring | `BaseManager`, manager load functions | Uses `throw`, `try`, `catch`, constants, and separated responsibilities |
| Week 13 performance | `Timer`, `Makefile` | Measures recommendation time and builds with `-O2` |
| Week 14 extension and presentation | Genre filter, demo docs | Adds genre filtering and prepared demo scripts |
| Week 15 database direction | `DatabaseExporter` | Exports movie data as a SQLite-compatible SQL script |

## Menu

```text
1. Add movie
2. Search by title
3. Show all movies
4. Show movies sorted by rating
5. Filter movies by genre
6. Add user
7. Show all users
8. Add rating
9. Show ratings for a movie
10. Show all ratings
11. Find most similar user
12. Compare two users similarity
13. Recommend movies for user
14. Reload CSV files
15. Export movies to SQL script
0. Save and exit
```

## Demo

Use the prepared automatic input:

```bash
./main < test_materials/auto_menu_input.txt
```

The demo shows all movies, finds the most similar user, compares two users, recommends movies, exports a SQL script, and saves data before exit.
