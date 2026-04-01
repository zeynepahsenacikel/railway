# RailMarshal: Railway Classification & Dispatch System
RailMarshal is a high-fidelity C++ simulation of a railway terminal. It manages the lifecycle of train wagons—from their arrival at the Classification Yard, sorting by destination and cargo type, to their final assembly and dispatch from the Departure Yard.


## 🚂 Core Features
* Automated Classification: Wagons are automatically sorted into specific blocks based on their destination and cargo type using a custom sorted doubly linked list.

* Intelligent Train Assembly:

* Cargo Grouping: Wagons of the same cargo type stay together.

* Weight Optimization: Blocks are appended in descending order based on their heaviest wagon.

* Hazardous Materials Safety: Hazardous cargo (e.g., OIL) is strictly placed at the end of the train, with a limit of one hazardous block per train.

* Dynamic Coupler Verification: A recursive safety check that verifies if any wagon's weight exceeds the maxCouplerLoad of the wagon before it. If an overload is detected, the train is automatically split into multiple sections.

* Auto-Dispatch System: Tracks have weight limits (AUTO_DISPATCH_LIMIT). If enabled, the system automatically departs the frontmost trains to make room for incoming ones.

* Memory Management: Implements custom move constructors and assignment operators (RAII) to handle linked list nodes efficiently without memory leaks.


## 🛠 Project Structure
* WagonList: A custom doubly linked list implementation handling wagon nodes.

* ClassificationYard: Manages the storage and sorting of wagons before they become a train.

* Train: Represents a collection of wagons with physics-based splitting logic.

* TrainTrack: Manages the queue of trains waiting for departure for specific destinations.

* RailMarshal: The "Brain" of the system that parses commands and coordinates between yards.


## 🔍 Implementation Details
* Sorting: Descending weight order using insertSorted.

* Safety Logic: Traversal from rear-to-front during coupler verification to accurately calculate cumulative pulling weight.

* Move Semantics: Optimized merging of wagon blocks using std::move to avoid expensive deep copies of large linked lists.