# GIT CHEATSHEET


[Video: So You Think You Know Git - FOSDEM 2024](https://www.youtube.com/watch?v=aolI_Rz0ZqY&t=675s)

### Where is the git config file located

`git config --list --show-origin`

### Useful aliases (for Git bash prompt in Windows)

To be placed in `~/.bashrc` (i.e. `%UserProfile%` in Windows)

```bash
alias gs='git switch'
alias branch='git checkout '
# Deletes all stale remote-tracking branches under . These stale branches have already been removed from the remote repository referenced by , but are still locally available in "remotes/":
alias cleanupStale='git remote prune origin'
```

```bash
alias diffs='git difftool -y'
alias filesincommit='git diff-tree --no-commit-id --name-only -r'
alias gstat='git status'
alias history='git log --oneline -10'
alias listbranches='git branch --list'
alias makebranch='git checkout -b'
alias gsync='git fetch && git pull'
```

### shortcuts

```bash
# double verbose: list local branches and the remote branch that is tracked for each local

git branch -vv

# fetch and prune refs to deleted branches

git branch -vv | grep 'origin/.*: gone]' | awk '{print $1}' | xargs git branch -d

# recent history with pretty formatting
 
git log --abbrev-commit --pretty=format:'%Cred%h%Creset -%C(yellow)%d%Creset %s %Cgreen(%cr) %C(bold blue)<%an>%Creset' -10
 
# recent history, wwithout submitter name
 
git log --abbrev-commit --pretty=format:'%Cred%h%Creset -%C(yellow)%d%Creset %s %Cgreen(%cr) %C(bold blue)%Creset' -10

# simplified log of 10 recent commits

git log --abbrev-commit --pretty=format:'%Cred[%h]%Creset -%C(yellow)%d%Creset %s' -10

# How to list all the files in a commit
# Preferred Way (because it's a plumbing command; meant to be programmatic)_

git diff-tree --no-commit-id --name-only -r bd61ad98

# Another Way (less preferred for scripts, because it's a porcelain command; meant to be user-facing_

git show --pretty="" --name-only bd61ad98

# changing a commit message
# https://help.github.com/articles/changing-a-commit-message/
# (useful, for instance if during a local commit you forget the JIRA key prefix as required by process guidelines)

# 'social commit': how to create pull requests with commits that contain acknowledgement of contribution of other developers (e.g. in a process of extreme programming). This way the author is different than the committer, so both names are contained in the commit, and shown on the ui (e.g. github code review)

git commit -m "We fixed this thing" -- author 'Jennifer H. Pair <jenny.pair@example.com>'
