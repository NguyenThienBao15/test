#pragma once

#include "Document.h"
#include "Loan.h"
#include "Reader.h"
#include "Repository.h"

#include <string>

Document *parseDocument(const std::string &line);
Reader *parseReader(const std::string &line, const FinePolicy *const policies[3]);
Loan parseLoan(const std::string &line, const Repository<Reader> &readerRepository, const Repository<Document> &documentRepository);
