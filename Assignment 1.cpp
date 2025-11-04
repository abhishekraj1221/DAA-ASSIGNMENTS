#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>
using namespace std;
// Structure for a single purchase entry
struct PurchaseEntry {
 string id;
 time_t created;
};
// Generate pseudo-random purchase data
void makeRandomPurchases(vector<PurchaseEntry> &records, int count) {
 tm start_tm = {};
 start_tm.tm_year = 2024 - 1900; // Base year: 2024
 start_tm.tm_mon = 10; // November (0 = Jan)
 start_tm.tm_mday = 15;
 start_tm.tm_hour = 9;
 time_t base_time = mktime(&start_tm);
 for (int i = 0; i < count; ++i) {
 // Random offset in minutes (~3 months range)
 int offset = rand() % 120000;
 time_t new_time = base_time + (offset * 60);
 records.push_back({
 "ORD" + to_string(1000 + i),
 new_time
 });
 }
}
// Merge two halves for merge sort
void mergeParts(vector<PurchaseEntry> &arr, int left, int mid, int right) {
 int sizeL = mid - left + 1;
 int sizeR = right - mid;
 vector<PurchaseEntry> leftPart(arr.begin() + left, arr.begin() + mid + 1);
 vector<PurchaseEntry> rightPart(arr.begin() + mid + 1, arr.begin() + right + 1);
 int i = 0, j = 0, k = left;
 while (i < sizeL && j < sizeR) {
 if (leftPart[i].created <= rightPart[j].created)
 arr[k++] = leftPart[i++];
 else
 arr[k++] = rightPart[j++];
 }
 while (i < sizeL) arr[k++] = leftPart[i++];
 while (j < sizeR) arr[k++] = rightPart[j++];
}
// Recursive merge sort
void sortRecords(vector<PurchaseEntry> &arr, int left, int right) {
 if (left >= right) return;
 int mid = left + (right - left) / 2;
 sortRecords(arr, left, mid);
 sortRecords(arr, mid + 1, right);
 mergeParts(arr, left, mid, right);
}
// Display first n purchases
void printTop(const vector<PurchaseEntry> &records, int n) {
 cout << "\n=== Showing Top " << n << " Records ===\n";
 for (int i = 0; i < n && i < (int)records.size(); ++i) {
 char buf[30];
 tm *timeinfo = gmtime(&records[i].created);
 strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
 cout << "ID: " << setw(8) << left << records[i].id
 << " | Time: " << buf << '\n';
 }
}
int main() {
 srand((unsigned)time(nullptr));
 const int TOTAL_RECORDS = 750000; // changed from 1,000,000
 vector<PurchaseEntry> purchases;
 purchases.reserve(TOTAL_RECORDS);
 makeRandomPurchases(purchases, TOTAL_RECORDS);
 sortRecords(purchases, 0, TOTAL_RECORDS - 1);
 printTop(purchases, 10) 

 return 0;

}