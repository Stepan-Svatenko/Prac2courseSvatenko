package app;

import java.util.*;

// SINGLETON PATTERN 
class Library {
    private static Library instance;
    private List<Book> books;
    private String name;

    private Library() {
        books = new ArrayList<>();
        name = "Lib";
        System.out.println("Lib (Singleton)");
    }

    public static Library getInstance() {
        if (instance == null) {
            instance = new Library();
        }
        return instance;
    }

    public void addBook(Book book) {
        books.add(book);
        System.out.println("book added: " + book.getTitle());
    }

    public List<Book> getBooks() {
        return books;
    }

    public String getName() {
        return name;
    }
}

// BRIDGE PATTERN

interface BookFormat {
    void display(String title, String author);

    String getFormatType();
}

class PaperFormat implements BookFormat {
    @Override
    public void display(String title, String author) {
        System.out.println("Paper Book: '" + title + "' by " + author);
    }

    @Override
    public String getFormatType() {
        return "Paper";
    }
}

class EBookFormat implements BookFormat {
    @Override
    public void display(String title, String author) {
        System.out.println("EBook: '" + title + "' by " + author);
    }

    @Override
    public String getFormatType() {
        return "Electronic";
    }
}

class AudioFormat implements BookFormat {
    @Override
    public void display(String title, String author) {
        System.out.println("Audio Book: '" + title + "' by " + author);
    }

    @Override
    public String getFormatType() {
        return "Audio";
    }
}

abstract class Book {
    protected String title;
    protected String author;
    protected BookFormat format;

    public Book(String title, String author, BookFormat format) {
        this.title = title;
        this.author = author;
        this.format = format;
    }

    public void show() {
        format.display(title, author);
    }

    public String getTitle() {
        return title;
    }

    public String getAuthor() {
        return author;
    }

    public BookFormat getFormat() {
        return format;
    }

    public abstract void accept(BookVisitor visitor);
}

class FictionBook extends Book {
    private int pages;

    public FictionBook(String title, String author, int pages, BookFormat format) {
        super(title, author, format);
        this.pages = pages;
    }

    public int getPages() {
        return pages;
    }

    @Override
    public void accept(BookVisitor visitor) {
        visitor.visitFiction(this);
    }
}

class ScienceBook extends Book {
    private String field;

    public ScienceBook(String title, String author, String field, BookFormat format) {
        super(title, author, format);
        this.field = field;
    }

    public String getField() {
        return field;
    }

    @Override
    public void accept(BookVisitor visitor) {
        visitor.visitScience(this);
    }
}

// VISITOR PATTERN
interface BookVisitor {
    void visitFiction(FictionBook book);

    void visitScience(ScienceBook book);
}

class BookInfoVisitor implements BookVisitor {
    @Override
    public void visitFiction(FictionBook book) {
        System.out.println("  Fiction: '" + book.getTitle() + "' - " +
                book.getPages() + " pages, Format: " + book.getFormat().getFormatType());
    }

    @Override
    public void visitScience(ScienceBook book) {
        System.out.println("  Science: '" + book.getTitle() + "' - Field: " +
                book.getField() + ", Format: " + book.getFormat().getFormatType());
    }
}

class BookStatisticsVisitor implements BookVisitor {
    private int fictionCount = 0;
    private int scienceCount = 0;
    private int totalPages = 0;

    @Override
    public void visitFiction(FictionBook book) {
        fictionCount++;
        totalPages += book.getPages();
    }

    @Override
    public void visitScience(ScienceBook book) {
        scienceCount++;
    }

    public void printStatistics() {
        System.out.println("\nLibrary Statistics:");
        System.out.println("  Fiction books: " + fictionCount);
        System.out.println("  Science books: " + scienceCount);
        System.out.println("  Total books: " + (fictionCount + scienceCount));
        System.out.println("  Total pages (fiction): " + totalPages);
    }
}

class FormatCounterVisitor implements BookVisitor {
    private int paperCount = 0;
    private int ebookCount = 0;
    private int audioCount = 0;

    @Override
    public void visitFiction(FictionBook book) {
        countFormat(book.getFormat());
    }

    @Override
    public void visitScience(ScienceBook book) {
        countFormat(book.getFormat());
    }

    private void countFormat(BookFormat format) {
        String type = format.getFormatType();
        if (type.equals("Paper"))
            paperCount++;
        else if (type.equals("Electronic"))
            ebookCount++;
        else if (type.equals("Audio"))
            audioCount++;
    }

    public void printFormatStats() {
        System.out.println("\nFormat Statistics:");
        System.out.println("  Paper books: " + paperCount);
        System.out.println("  E-books: " + ebookCount);
        System.out.println("  Audio books: " + audioCount);
    }
}

public class Main {
    public static void main(String[] args) {
        System.out.println("Library Management System:\n");

        Library library1 = Library.getInstance();
        Library library2 = Library.getInstance();
        System.out.println("Are references the same? " + (library1 == library2));
        System.out.println("Library name: " + library1.getName() + "\n");

        System.out.println("Creating books:\n");

        BookFormat paper = new PaperFormat();
        BookFormat ebook = new EBookFormat();
        BookFormat audio = new AudioFormat();

        Book book1 = new FictionBook("Harry Potter", "J.K. Rowling", 500, paper);
        Book book2 = new FictionBook("1984", "George Orwell", 328, ebook);
        Book book3 = new ScienceBook("Physics Basics", "Dr. Smith", "Physics", paper);
        Book book4 = new ScienceBook("Chemistry Today", "Dr. Jones", "Chemistry", audio);

        library1.addBook(book1);
        library1.addBook(book2);
        library1.addBook(book3);
        library1.addBook(book4);

        System.out.println("\nDisplaying books:");
        for (Book book : library1.getBooks()) {
            book.show();
        }

        System.out.println("Getting book information:\n");

        BookInfoVisitor infoVisitor = new BookInfoVisitor();
        for (Book book : library1.getBooks()) {
            book.accept(infoVisitor);
        }

        System.out.println("\nCalculating statistics:\n");
        BookStatisticsVisitor statsVisitor = new BookStatisticsVisitor();
        for (Book book : library1.getBooks()) {
            book.accept(statsVisitor);
        }
        statsVisitor.printStatistics();

        FormatCounterVisitor formatVisitor = new FormatCounterVisitor();
        for (Book book : library1.getBooks()) {
            book.accept(formatVisitor);
        }
        formatVisitor.printFormatStats();

    }
}