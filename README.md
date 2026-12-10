# DiffTool

A basic tool to show the difference between two files.

## Usage
```> diff_tool <input_file_1> <input_file_2>```

## Example output
```> diff_tool ./test_files/test2.txt ./test_files/test3.txt```
gives:
```
  This is a line
+ This is also a line
+ But is this a line?
- Is this a line?
- This is the last line
  Oops this is the last line now though
+ But wait what is this? Another line?!
```
