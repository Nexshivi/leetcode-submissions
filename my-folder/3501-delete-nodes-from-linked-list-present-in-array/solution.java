/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) { this.val = val; this.next = next; }
 * }
 */
class Solution {
    public ListNode modifiedList(int[] nums, ListNode head) {
       Set<Integer> toRemove = new HashSet<>();
        for (int num : nums) {
            toRemove.add(num);
             }

        // Step 2: skip past any leading nodes that need removal
        while (head != null && toRemove.contains(head.val)) {
            head = head.next;
        }
        if (head == null) return null;

        // Step 3: walk the rest of the list, unlinking bad nodes
        ListNode curr = head;
        while (curr.next != null) {
            if (toRemove.contains(curr.next.val)) {
                curr.next = curr.next.next; // skip it
            } else {
                curr = curr.next;
            }
        }

        return head;
    }
}
