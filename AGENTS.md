## Rules about agent action:
- do not automatically start doing changes on the repository after i ask a question. You can propose a solution, but only start to do a change if the prompty explicitly asks you to
- you can call git commands that 'read' status or data, but not automatically call ones that changes the state of the repo, unless explicitly asked
- if i ask you do to code changes, always append lines in the file .COMMIT_STASH.txt at the root of the repository, to summarize the changes, in order to prepare for the next commit message

## Some review rules to check:

### C++ Code style review rules:
- namespace closing braces should have a comment recalling the namespace when the namspace area is greater than 50 lines. for example, the line of the closing brace of a namespace AAA should look like '<indentation..>} // namespace AAA'
- global const/constexpr values should be in all upper case
- opening braces should be on a new line
- all sources and headers should have a license header
- If all calls of a method always have a compile time constant passed to the arguments, review should suggest as a NIT to maybe convert that argument to a template argument