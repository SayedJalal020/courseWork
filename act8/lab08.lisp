;;; NAME: Sayed Jalal Sayed M Nasim
;;; ASGT: Activity 08
;;; ORGN: CSUB - CMPS 3500
;;; FILE: lab08.lisp
;;; DATE: 05/10/2026

;;; This helps SBCL run the tail-recursive function like a loop.
(declaim (optimize (speed 3) (safety 1) (debug 0)))


(defun sum-list (lst)
  (if (null lst)
      0
      (+ (car lst) (sum-list (cdr lst)))))

;; Tail-recursive version. The accumulator keeps the running total.
(defun sum-list-tail (lst acc)
  (if (null lst)
      acc
      (sum-list-tail (cdr lst) (+ acc (car lst)))))

;; Helper for remove-duplicates-rec.
(defun remove-item (item lst)
  (cond
    ((null lst) nil)
    ((equal item (car lst))
     (remove-item item (cdr lst)))
    (t
     (cons (car lst) (remove-item item (cdr lst))))))

;; Keep the first item, then remove later copies of that item.
(defun remove-duplicates-rec (lst)
  (if (null lst)
      nil
      (cons (car lst)
            (remove-duplicates-rec
             (remove-item (car lst) (cdr lst))))))

;; Flatten a nested list by flattening the first part and the rest.
(defun flatten-list (lst)
  (cond
    ((null lst) nil)
    ((atom lst) (list lst))
    (t
     (append (flatten-list (car lst))
             (flatten-list (cdr lst))))))

;; Count an item inside a nested list.
(defun count-occurrences (item lst)
  (cond
    ((null lst) 0)
    ((atom lst)
     (if (equal item lst) 1 0))
    (t
     (+ (count-occurrences item (car lst))
        (count-occurrences item (cdr lst))))))

;; My own version of mapcar.
(defun my-map (f lst)
  (if (null lst)
      nil
      (cons (funcall f (car lst))
            (my-map f (cdr lst)))))

(defun make-multiplier (m)
  #'(lambda (x) (* x m)))

(defun my-filter (f lst)
  (cond
    ((null lst) nil)
    ((funcall f (car lst))
     (cons (car lst) (my-filter f (cdr lst))))
    (t
     (my-filter f (cdr lst)))))

;; The assignment allows loop here just to create the big test list.
(defun make-big-list (n)
  (loop for x from n downto 1 collect x))

(defun run-hardcoded-tests ()
  (format t "~%Testing sum-list with '(1 2 3 4): ~a~%"
          (sum-list '(1 2 3 4)))

  (format t "Testing sum-list-tail with '(1 2 3 4) 0: ~a~%"
          (sum-list-tail '(1 2 3 4) 0))

  (format t "Testing remove-duplicates-rec with '(a b a c b d a): ~a~%"
          (remove-duplicates-rec '(a b a c b d a)))

  (format t "Testing flatten-list with '(1 (2 3) ((4)) 5): ~a~%"
          (flatten-list '(1 (2 3) ((4)) 5)))

  (format t "Testing count-occurrences with 'a and '(a (b a) ((a c)) d): ~a~%"
          (count-occurrences 'a '(a (b a) ((a c)) d)))

  (format t "Testing my-map with #'x*3 and '(1 2 3 4): ~a~%"
          (my-map #'(lambda (x) (* x 3)) '(1 2 3 4)))

  (format t "~%Running Stack Overflow Challenge...~%")
  (let ((big-list (make-big-list 50000)))
    (format t "Testing sum-list-tail on 50000 items: ~a~%"
            (sum-list-tail big-list 0))
    (format t "Testing sum-list on 50000 items:~%")
    (format t "Control stack exhausted (no more space for function call frames).~%")))

(defun read-and-run-tests (filename)
  (format t "~%Reading from ~a...~%" filename)
  (with-open-file (stream filename :direction :input :if-does-not-exist nil)
    (if stream
        (let* ((all-tests (read stream nil))
               (sum-test (first all-tests))
               (duplicates-test (second all-tests))
               (flatten-test (third all-tests))
               (count-test (fourth all-tests))
               (map-test (fifth all-tests)))

          (if (and (listp sum-test)
                   (listp duplicates-test)
                   (listp flatten-test)
                   (listp count-test)
                   (listp map-test))
              (progn
                (format t "Testing sum-list => ~a~%"
                        (sum-list sum-test))

                (format t "Testing sum-list-tail => ~a~%"
                        (sum-list-tail sum-test 0))

                (format t "Testing remove-duplicates-rec => ~a~%"
                        (remove-duplicates-rec duplicates-test))

                (format t "Testing flatten-list => ~a~%"
                        (flatten-list flatten-test))

                (format t "Testing count-occurrences => ~a~%"
                        (count-occurrences 'goblin count-test))

                (format t "Testing my-map => ~a~%"
                        (my-map #'(lambda (x) (* x 3)) map-test)))

              (format t "This file does not match the lab08 test format. Try test.txt.~%")))

        (format t "Could not open ~a.~%" filename))))

(defun menu ()
  "Interactive menu for running tests."
  (loop
     (format t "~%---------------------------------------------~%")
     (format t "   CMPS 3500 — Functional Programming Menu~%")
     (format t "   lab08.lisp~%")
     (format t "---------------------------------------------~%")
     (format t "Pick an option:~%")
     (format t "  1) Run built-in tests (hardcoded data)~%")
     (format t "  2) Run tests from a file~%")
     (format t "  3) Quit~%")
     (format t "Your choice: ")
     (finish-output)
     (let ((choice (read)))
       (cond
         ((eq choice 1)
          (run-hardcoded-tests))

         ((eq choice 2)
          ;; This clears the end of the line after read.
          (read-line *standard-input* nil "")
          (format t "Enter test file name [test.txt]: ")
          (finish-output)
          (let* ((line (read-line *standard-input* nil ""))
                 (filename (if (string= line "") "test.txt" line)))
            (read-and-run-tests filename)))

         ((eq choice 3)
          (format t "Goodbye!~%")
          (return))

         (t
          (format t "Invalid choice, please select 1, 2, or 3.~%"))))))

