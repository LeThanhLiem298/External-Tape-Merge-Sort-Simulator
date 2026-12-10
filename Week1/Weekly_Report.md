# WEEK 1 REPORT – UNDERSTAND & PLAN

## External (Tape) Merge Sort Simulator

**Course:** DASA240179E_01FIE – Data Structures and Algorithms

**Instructor:** Huynh Xuan Phung

**Team Members:**
- Student ID: 25110009 ( Name: Trinh Chi Bao)
- Student ID: 25110035 ( Name: Le Thanh Liem)

**Project Reference:** *The Art of Computer Programming, Volume 3, Section 5.4 – External Sorting*

**Reporting Period:** Week 1

**Report Theme:** Understand & Plan

## 1. Introduction

### 1.1. Background

Many computer science applications require a data sorting function. Typically, it is assumed that the data to be sorted can be accommodated in a computer’s main memory (RAM). However, this assumption may not hold in some real-life scenarios where the size of the data is very large.

Where the data cannot fit in a computer’s main memory, it is inefficient (or in some cases even impossible) to attempt to bring all the data into RAM. Consequently, special external sorting methods can be used. Secondary storage, for example files or simulated tapes, is used to facilitate sorting of data.

One popular external sorting method is External Merge Sort. This works by breaking up a data set so that it can be stored in memory. Each sub-set is then sorted and merged in order to create the final, fully-Sorted Data set.

### 1.2. Project Overview

This project will investigate and develop external sorting methods, with an emphasis on Classical K-way Merge and Polyphase Merge.

Following on from the first round of project development, the simulator currently has the capability to generate data runs, merge data and also carry out K-way merging (where K is variable).

For the final phase of this project, the investigation will centre on contrasting the effectiveness of classical K-way merge and Polyphase Merge. Specifically, this will include consideration of the number of merge passes and I/O cost.

Variable memory buffer and block/page sizes will be allowed. Information regarding the number of bytes read from, and written to, secondary storage will be gathered. Performance will then be assessed, using large data sets.

### 1.3. Project Objectives

This project aims to:

Understand and develop external sorting methods, suitable for data that cannot wholly reside within a computer’s main memory.

Develop a Polyphase Merge method and compare its performance with that of a Classical K-way Merge.

Measure the total number of bytes that are both read from and written to secondary storage throughout a sorting process.

Investigate how the size of a memory buffer and the block/page size affects I/O costs.

Assess performance using a realistic data set of at least 1GB.

Compare theoretical and experimentally-obtained data.

Investigate the balance between CPU and external I/O costs.

## 2. Problem Restatement

How can extremely large data sets be sorted when the main memory capacity is inadequate to accommodate all of the data?

Whilst conventional sorting methods require data to be able to fit within a computer’s main memory, external sorting must be adopted if the data set is much larger than the memory. As with internal sorting, external sorting breaks up data into sub-sets. Secondary storage is then used to store partially-Sorted Data.

Two external sorting methods will be investigated and compared within this project:

Classical K-way Merge – sequentially merges together a number of Sorted Data runs so that eventually one fully-Sorted Data set is obtained.

Polyphase Merge – sorts data onto a number of tapes or streams and then merges them together in a specified sequence in order to avoid superfluous merges.

Various factors will be analysed to assess the effectiveness of these methods. These include data set size, memory buffer size, merge sequence and block/page size.

Specifically, the project must address:

How does Polyphase Merge contrast with Classical K-way Merge in terms of both merge pass count and overall I/O cost?

What is the impact of varying memory buffer and block/page sizes on the number of bytes that are read from and written to secondary storage?

How can external sorting be carried out for data sets of at least 1GB if the memory buffer is at least ten times smaller than the data set?

To what extent do experimental findings align with theoretical expectations regarding the number of merge passes?

Is the sorting process more restricted by CPU or external I/O costs, according to various settings?

Ultimately, a simulator will be developed which demonstrates external sorting methods. Information about I/O costs will be recorded. Experimental data will also be gathered in order to assess the performance of the methods.

## 3. Proposed Approach and Data Structures

### 3.1. Proposed Approach

External Merge Sort will be employed as the main sorting method. Rather than bringing in all data in a set, the simulator will break up data and store sub-sets within a computer’s memory buffer.

The sorting process will follow these steps:

Run Generation – Read a sub-set of data into memory. Once sorted, the data will be output to an external file. Each sub-set of Sorted Data is termed a data run.

Merge – Merge together several data runs to form further, larger Sorted Data runs. Classical K-way Merge and Polyphase Merge will both be supported by the simulator for comparison purposes.

I/O Measurement – Monitor the number of bytes read from and written to secondary storage.

Performance Assessment – Assess performance by running experiments which vary data set size, memory buffer size, merge sequence and block/page size.

Result Comparison – Contrast experimental findings with theoretical expectations to assess the performance of the algorithms.

### 3.2. Proposed Data Structures

| Data Structure | Function |
|---|---|
| Array/memory buffer | Temporarily holds data within a computer’s main memory during the run generation phase. |
| Sorted Data run files | Retain externally the partially-Sorted Data sub-sets. |
| Min-Heap | Assists in identifying the smallest available data value from a number of data runs, during K-way merging. |
| Tape/stream | Simulates the linear input and output tapes/streams utilised in merging. |
| I/O counter | Monitors the total number of bytes read from and written to secondary storage. |
| Configuration Structure | Records information relating to data set size, memory buffer size, merge sequence and block/page size. |

### 3.3. Justification for the Proposed Approach

As External Merge Sort can sort large data sets, it is an appropriate choice for this project. Furthermore, only a limited section of data needs to be held within a computer’s main memory at any one time.

A memory buffer is important in order to manage memory. External storage is also used to retain partially-Sorted Data, so that not all data needs to be held within a computer’s main memory.

As previously mentioned, a min-heap is well suited to supporting Classical K-way Merge. It enables the most recently available smallest data value to be effectively identified from several data runs.

A tape/stream Data Structure is key for simulating linear secondary storage. It also enables the influence of differing merge sequences on merge pass count and I/O costs to be investigated.

Explicit I/O counters facilitate objective quantification which can subsequently be compared to both theoretical and experimental data.

## 4. Hand Trace – Manual Simulation

### 4.1. Input Data and Configuration

To illustrate core External Merge Sort principles, the following small data set is analysed:

Input data: 42, 17, 8, 33, 25, 10

Configuration details:

Number of data items = 6

Memory buffer size = 2 data items

Merge sequence = 2-way merge

Initial number of data runs = 3

### 4.2. Run Generation

The input data is separated into three sub-sets. No sub-set exceeds the memory buffer size and each is individually sorted within a computer’s main memory.

| Run | Original data sub-set | Sorted Data run |
|---|---|---|
| 1 | 42, 17 | 17, 42 |
| 2 | 8, 33 | 8, 33 |
| 3 | 25, 10 | 10, 25 |

Following run generation, three Sorted Data runs are saved to external files.

### 4.3. Merge Pass 1

Run 1 (17, 42) and run 2 (8, 33) are merged together to give:

8, 17, 33, 42.

Run 3 remains unaffected and is still:

10, 25.

### 4.4. Merge Pass 2

There are now two Sorted Data runs:

Run A – 8, 17, 33, 42

Run B – 10, 25

### 4.5. Final Result

Run A (8, 17, 33, 42) and run B (10, 25) are merged together to obtain the final, fully-Sorted Data set:

8, 10, 17, 25, 33, 42.

Final result

8, 10, 17, 25, 33, 42

This example shows how data is segmented into sub-sets that fit within a computer’s memory. Sorted Data runs are then created. Successive merging processes are then implemented to obtain a fully-Sorted Data run.

### 4.6. Handwritten Evidence

As there are six data items and a memory buffer size of two, there are initially three data runs. A 2-way merge sequence is used and so two merge passes are needed.

Evidence from the hand trace can be found within the HandTrace file.

## 5. Test Plan

### 5.1. Testing Objectives

Tests will be undertaken to confirm that the External (Tape) Merge Sort Simulator is both correct and reliable. Testing will focus on data sorting, memory buffer usage, merging and I/O aspects.

### 5.2. Planned Test Cases

| Test Case | Input/configuration | Expected Outcome |
|---|---|---|
| Small unsorted data set | Unsorted data set of between 5 and 8 data items. | Output should be in ascending order. |
| Already Sorted Data | Already Sorted Data set. | Output should continue to be correctly ordered. |
| Reverse-Sorted Data | Data set in descending order. | Output should be in ascending order. |
| Data with duplicate values | Data set consisting of some duplicate data items. | All duplicates should be maintained and ordered correctly. |
| Empty Input file | Input file with no data items. | Program should successfully process this file. |
| Large data set | Data set exceeding the available memory buffer size. | Program should sort data and utilise external storage. |
| Different merge sequences | Various k values. | Simulator should output identical correct data ordering. |
| Different block/page sizes | Various block/page sizes. | Corresponding I/O information should be recorded. |

### 5.3. Evaluation Criteria

Performance will be assessed against the following standards:

Correct data sorting – Output should be in ascending order and include all data items from the input data set.

Memory buffer compliance – Memory buffer size restrictions should be respected.

Correct merging – Both Classical K-way Merge and Polyphase Merge should successfully sort data.

Accurate I/O measurement – The simulator must reliably record the number of bytes that are both read from and written to external storage.

Performance – Merge pass count, overall I/O volume and processing duration should be noted and compared.

### 5.4. Planned Experimental Configurations

Experiments will be conducted for differing:

- Data set sizes.
- Memory buffer sizes.
- Merge sequences (k values).
- Block/page sizes.
- Merge types (Classical K-way Merge and Polyphase Merge).

## 6. First-Round Implementation Review

### 6.1. Existing Implementation

The first round of project development forms a basis upon which to further develop the External (Tape) Merge Sort Simulator.

Features of the existing implementation include:

Run generation – Segments data and sorts it. Sub-sets are then saved to temporary external files.

Classical K-way Merge – Merges several data runs, using a variable merge sequence.

Min-heap – Facilitates effective identification of the smallest currently available data item from multiple data runs.

I/O counters – Log the logical number of bytes that are read from, and written to, secondary storage.

Testing and benchmarking – Includes test and benchmark configurations to allow assessment of performance.

### 6.2. Identified Limitations

Although the first round of project development is a good basis for further development, there are aspects that need to be enhanced in order to fully meet all project requirements.

Currently, a full Polyphase Merge merge sequence along with tape distribution and rotation functionality is not implemented.

Whilst the current I/O counters quantify the logical number of bytes processed by the program, they do not necessarily reflect actual disk I/O.

Only CPU time is currently analysed in the benchmarking tool. Realistic performance assessment also necessitates the inclusion of wall-clock time measurement.

As the final project involves assessing performance for data sets of at least 1GB, this must be incorporated and documented.

Further mathematical analysis is also required in order to determine, based on data set, memory buffer and merge sequence size, the expected number of merge passes.

### 6.3. Planned Improvements

During the final project phase, the team will:

Implement a Polyphase Merge method.

Compare the performance of Polyphase Merge and Classical K-way Merge, using identical configurations.

Enhance I/O measurement and introduce variable block/page sizes.

Carry out experiments involving large data sets (of at least 1GB).

Record both wall-clock time and overall I/O volume.

Compare experimental and theoretical data.

The first round of project development will act as a base upon which to further develop the project. Enhancements will therefore be made to existing code rather than discarding it without justification.

## 7. Project Plan and Tasks

### 7.1 Project Plan

The project will be broken down into sections so as to fulfill the project requirement(s).

| Section | Action(s) | Expected result(s) |
|---|---|---|
| 1 Investigation, Design and Planning | Investigate project requirements. Carry out external merge research. Carry out initial implementation analysis. Formulate and plan design and testing. | Good understanding of the issue(s), solution and project plan. |
| 2 Implementation | Further development of functionality for Polyphase Merge. Improvement of I/O analysis. | Appropriate implemented algorithms and initial test results. |
| 3 Testing and analysis | Test using varying data, buffer size, merge order and block/page size. Carry out analysis. | Test and analysis results. Theoretical and test results for comparison. |
| 4 Completion | Complete the project. Analyse test results. Formulate report. Source code analysis. | Complete project accompanied by relevant documentation, test results and presentation. |

### 7.2 Tasks

Whilst each Team Member will be responsible for particular aspects of the project, they will also take part in design analysis, testing and general project solution understanding.

| Team Member | Tasks |
|---|---|
| 1 | Carry out research into external merge mechanisms. Analyse source code. Develop Classical K-way Merge. Undertake mathematical analysis. |
| 2 | Research Polyphase Merge. Develop tape/stream simulation. Improve I/O analysis. Formulate benchmarking resources. |
| Both | Analyse design. Test. Compare test results. Formulate report. Prepare for personal presentation. |

### 7.3 Working together and review

Team Members will continually review one another’s work so as to ensure that the project solution is in line with specification.

It is expected that each member will have a good knowledge of the project including the sorting mechanism, data structures, I/O analysis and test results. Tasks will be divided so that project work can be efficiently organised. However, this does not imply that each member will only have knowledge in relation to one project area.

## 8. Personal Teach-back

### 8.1. Member 1 – Understanding and Explanation

**Student ID:** 25110035
**Student Name:** Le Thanh Liem

**Understanding of External Merge Sort:**

External Merge Sort is used to sort datasets that are too large to fit into RAM. It divides the data into smaller portions, sorts each portion in memory, and stores them as sorted runs in external files. These runs are then merged until one sorted output remains.

**Explanation of the Hand Trace:**

Input: 42, 17, 8, 33, 25, 10

With a buffer capacity of two elements, the input is divided into three sorted runs:

- Run 1: 17, 42
- Run 2: 8, 33
- Run 3: 10, 25

In the first merge pass, Run 1 and Run 2 are combined into 8, 17, 33, 42, while Run 3 remains unchanged.

In the second pass, the two remaining runs are merged to produce the final result:

8, 10, 17, 25, 33, 42

**Why the Selected Data Structures Are Appropriate:**

- Memory Buffer: Limits the amount of data stored in RAM.
- Sorted Run Files: Store intermediate sorted data.
- Min-Heap:** Helps select the smallest element during merging.
- Tape/Stream: Simulates sequential data access.

**Related Course Concepts:**

- Sorting Algorithms
- Arrays and Memory Management
- Heap Data Structures
- Algorithm Analysis
- External Sorting

### 8.2. Member 2 – Understanding and Explanation

Student ID: 25110009


### 8.3. Shared Learning Commitment

Both team members are expected to understand the overall project and be able to explain the following topics:

- The purpose and workflow of External Merge Sort.
- Run generation and merging processes.
- Differences between Classical K-way Merge and Polyphase Merge.
- The roles of memory buffers, heaps, and tapes/streams.
- I/O costs and the relationship between theoretical and experimental performance.

## 9. AI Engagement and Reflection

### 9.1 AI Engagement

Our team accessed AI to provide support for both our investigation and planning for the project. Thus, AI was utilised to both gain and organise our knowledge in these areas.

| Task | AI resource | Team review and contribution |
|---|---|---|
| Understand requirement(s) | Assisted in gaining knowledge of, and understanding, the objective and requirement(s) of External (Tape) Merge Sort. | Reviewed assignment requirements and identified key project areas for investigation. |
| Investigate External Merge Sort | Assisted in gaining knowledge of data run formation and merging. Also analysed memory buffer function. | Reviewed this information to enhance our knowledge of Merge Sort. |
| Report formulation | Assisted in improving English. | Reviewed and edited to ensure that the report precisely conveys our knowledge and project plans. |

### 9.2 Evaluation of AI Engagement

AI resources were accessed to boost our team’s knowledge and to support our report formulation. This information was then team reviewed and modified so as to ensure its suitability and to make sure that it was in line with our knowledge of the project.

### 9.3 Reflection and Learning

Within our investigation we have built-up our knowledge of why external sorting is necessary for data which exceeds the capacity of a computer’s main memory.

We have also learnt more about the essential components of data run formation and merging. We further realised the importance of memory buffers, spool files and I/O analysis.

It has been emphasised that when analysing algorithm efficiency, in addition to examining the resultant fully-Sorted Data set, it is important to evaluate the number of merges, data transportation, memory consumption and processing duration.

Looking ahead, our team will focus on finishing the project including undertaking tests. We will then independently analyse and verify our results. As before, AI will continue to be accessed to supplement our knowledge but our team will be responsible for analysing, verifying and conveying our understanding of the final project solution.