# Your first pull request

A short walkthrough for a first time contributor. Replace `YOUR-USERNAME` with your GitHub username.

1. Claim an issue. Pick an unclaimed issue and comment that you would like to work on it.
2. Fork this repository with the Fork button, then clone your fork:

   ```bash
   git clone https://github.com/YOUR-USERNAME/dynfetch.git
   cd dynfetch
   git remote add upstream https://github.com/BDadmehr0/dynfetch.git
   ```

3. Create a branch for your change:

   ```bash
   git checkout main
   git pull upstream main
   git checkout -b fix/short-description
   ```

4. Make your edit. Keep it small and focused on one issue.
5. Build and test:

   ```bash
   make
   make test
   ./dynfetch --help
   ```

6. Review and commit only the files you meant to change:

   ```bash
   git status
   git add path/to/changed-file
   git diff --cached
   git commit -m "fix: describe your change"
   ```

7. Push and open a pull request:

   ```bash
   git push origin fix/short-description
   ```

   Then open a pull request into `main`, explain what changed and why, link the issue with `Closes #123`, and note how you tested it.
8. Respond to review comments by pushing more commits to the same branch.

See [CONTRIBUTING.md](../CONTRIBUTING.md) for build requirements and code style.
