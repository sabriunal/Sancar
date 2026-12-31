/* Sancar -- a puzzle game about atoms and molecules.
 * Copyright (C) 2026 Sabri Ünal
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Runs a module of JavaScript with the engine of Qt: calls the function
 * "run" it exports with the contents of a file, and prints what it
 * returns.
 *
 * Usage: run-module MODULE FILE
 */

#include <QCoreApplication>
#include <QFile>
#include <QJSEngine>

#include <cstdio>

int main (int argc, char *argv[])
{
  QCoreApplication app (argc, argv);
  QJSEngine engine;

  if (argc != 3)
    {
      fprintf (stderr, "usage: run-module MODULE FILE\n");
      return 2;
    }

  QFile file (QString::fromLocal8Bit (argv[2]));
  if (!file.open (QIODevice::ReadOnly))
    {
      fprintf (stderr, "run-module: %s cannot be read\n", argv[2]);
      return 1;
    }

  QJSValue module = engine.importModule (QString::fromLocal8Bit (argv[1]));
  QJSValue result = module;
  if (!module.isError ())
    result = module.property (QStringLiteral ("run")).call ({ QString::fromUtf8 (file.readAll ()) });
  if (!result.isString ())
    {
      fprintf (stderr, "run-module: %s:%d: %s\n", argv[1],
               result.property (QStringLiteral ("lineNumber")).toInt (),
               qPrintable (result.toString ()));
      return 1;
    }

  puts (result.toString ().toUtf8 ().constData ());
  return 0;
}
