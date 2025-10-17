# Description
The source codes of shadow. We recommend a software environment with Linux Ubuntu 24.04, GCC 13.3.0, and CMake 3.28.3
##  Directories

### (1) datasets
We have placed a running example in this directory, which can be used to further understand the details of the shadow algorithm.
Due to the limitation of uploading large files, we only release the Alexa dataset on Github.
You can find all the datasets on Zenodo (https://doi.org/10.5281/zenodo.17374426).

### (2) tables
    
We use a regular expression matching engine (http://regex.wustl.edu) to export DFA tables and convert the tables into state transition table form. The matching programs read these transition tables to construct the regular expression matching engine.

### (3) matching

This directory contains the source codes of the matching. Each method includes a compile.sh script and some execution scripts for generating executable programs and reproducing results.

## How-to
Please fetch the code from the repository, ensure software dependencies, and run the scripts to obtain the corresponding results. The results will be printed on the console after finishing the evaluation.


## (2) Matching

Enter the matching directory and run the following commands to obtain the skipped ratio and matching time in Table 2 and Fig.7. We dismiss the time of checking and recording the matched patterns in Algorithm 2.

``` bash
$ cd  matching/scripts
$ bash compile.sh
$ bash run.sh
```

