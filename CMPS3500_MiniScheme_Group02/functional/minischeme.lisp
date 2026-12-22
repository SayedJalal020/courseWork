(defun read-file (path)
  (with-open-file (stream path)
    (let ((content (make-string (file-length stream))))
      (read-sequence content stream)
      content)))

(defun tokenize (input)
  (format t "Tokens:~%")
  (dolist (tok (split-sequence:split-sequence #\Space input))
    (format t "  ~A~%" tok)))

(defun main ()
  (let ((args sb-ext:*posix-argv*))
    (if (< (length args) 2)
        (progn
          (format t "Status: ERROR~%")
          (format t "Error: no input file provided~%"))
        (let ((content (read-file (second args))))
          (tokenize content)
          (format t "Status: OK~%")
          (format t "Result: (Lisp implementation in progress)~%")
          (format t "Type: unknown~%")))))

(main)
