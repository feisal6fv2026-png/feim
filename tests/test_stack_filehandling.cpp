#include "../src/algorithms.h"
#include "../src/io.h"
#include "../src/stack.h"
#include "../src/utils.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <fstream>
#include <cstdio>

static bool approx(double a, double b, double eps = 0.000001) {
    return std::fabs(a - b) <= eps;
}
static std::string header() {
    return "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
}

static void testStackLifo() {
    ActionStack s; initStack(s);
    assert(isEmpty(s) && !isFull(s) && stackSize(s)==0);
    assert(peek(s) == nullptr);

    Action a1; a1.type=ActionType::ADD; a1.description="ADD A";
    Action a2; a2.type=ActionType::UPDATE; a2.description="UPDATE B";
    Action a3; a3.type=ActionType::DELETE_REC; a3.description="DELETE C";
    assert(push(s,a1)); assert(push(s,a2)); assert(push(s,a3));
    assert(!isEmpty(s) && stackSize(s)==3);
    assert(peek(s)->description=="DELETE C");

    Action out;
    assert(pop(s,out)); assert(out.description=="DELETE C");
    assert(pop(s,out)); assert(out.description=="UPDATE B");
    assert(pop(s,out)); assert(out.description=="ADD A");
    assert(isEmpty(s));
    assert(!pop(s,out));
    std::cout << "[PASS] stack LIFO push/pop/peek/isEmpty\n";
}

static void testStackOverflow() {
    ActionStack s; initStack(s);
    Action a; a.type=ActionType::ADD; a.description="X";
    for (int i=0;i<ActionStack::MAX;i++) assert(push(s,a));
    assert(isFull(s) && stackSize(s)==ActionStack::MAX);
    assert(!push(s,a));
    Action out; assert(pop(s,out)); assert(!isFull(s));
    std::cout << "[PASS] stack overflow check (kapasitas tetap)\n";
}

static void testCsvRoundTripCompare() {
    const std::string path="/tmp/k04_roundtrip.csv";
    Node* head=nullptr;
    Candidate c1; c1.id="R1"; c1.nama="Nama,Satu"; c1.volumeTersedia=123.4567890123;
    c1.indeksKualitas=80.5; c1.kontinuitas=12.25; c1.kebutuhan=456.7891234567; c1.jarak=2.75;
    c1.status=Status::VALID; c1.alasanStatus="";
    Candidate c2; c2.id="R2"; c2.nama="Nama \"Dua\""; c2.volumeTersedia=0; c2.indeksKualitas=0;
    c2.kontinuitas=0; c2.kebutuhan=0; c2.jarak=0; c2.status=Status::VALID;
    head=insertBack(head,c1); head=insertBack(head,c2);

    std::string err;
    assert(saveCsv(path,head,err));
    clearList(head);

    LoadResult r=loadCsvToList(path);
    assert(r.error.empty());
    assert(r.loaded==2);
    Node* a=findById(r.head,"R1"); Node* b=findById(r.head,"R2");
    assert(a && b);
    assert(a->data.nama=="Nama,Satu");
    assert(b->data.nama=="Nama \"Dua\"");
    assert(approx(a->data.volumeTersedia,123.4567890123,1e-9));
    assert(approx(a->data.kebutuhan,456.7891234567,1e-9));
    assert(approx(b->data.jarak,0.0));
    clearList(r.head);
    std::remove(path.c_str());
    std::cout << "[PASS] save/load CSV round-trip + escaping + presisi Angka\n";
}

static void testTransactionalErrors() {
    // active data must remain intact when load fails
    Node* head=nullptr;
    Candidate keep; keep.id="KEEP"; keep.nama="Aman"; keep.volumeTersedia=100; keep.indeksKualitas=80;
    keep.kontinuitas=10; keep.kebutuhan=200; keep.jarak=1; keep.status=Status::VALID;
    head=insertBack(head,keep);

    const std::string missing="/tmp/k04_tidak_ada.csv";
    std::remove(missing.c_str());
    LoadResult r1=loadCsvToList(missing);
    assert(!r1.error.empty() && r1.head==nullptr && r1.loaded==0);

    const std::string bad="/tmp/k04_bad.csv";
    { std::ofstream out(bad); out << header(); out << "B1,N1,100,80,10,100,1,VALID,SYNTHETIC,42\n"; out << "B2,N2,abc,80,10,100,1,VALID,SYNTHETIC,42\n"; }
    LoadResult r2=loadCsvToList(bad);
    assert(!r2.error.empty() && r2.head==nullptr && r2.loaded==0);

    const std::string empty="/tmp/k04_empty.csv";
    { std::ofstream out(empty); }
    LoadResult r3=loadCsvToList(empty);
    assert(!r3.error.empty() && r3.head==nullptr && r3.loaded==0);

    const std::string fewer="/tmp/k04_fewer.csv";
    { std::ofstream out(fewer); out << header(); out << "F1,N1,100,80,10,100,1,VALID,SYNTHETIC\n"; }
    LoadResult r4=loadCsvToList(fewer);
    assert(!r4.error.empty() && r4.head==nullptr && r4.loaded==0);

    const std::string quote="/tmp/k04_quote.csv";
    { std::ofstream out(quote); out << header(); out << "Q1,\"Nama belum tutup,100,80,10,100,1,VALID,SYNTHETIC,42\n"; }
    LoadResult r5=loadCsvToList(quote);
    assert(!r5.error.empty() && r5.head==nullptr && r5.loaded==0);

    assert(countNodes(head)==1);
    assert(findById(head,"KEEP") != nullptr);

    std::remove(bad.c_str()); std::remove(empty.c_str()); std::remove(fewer.c_str()); std::remove(quote.c_str());
    clearList(head);
    std::cout << "[PASS] load transaksional: file hilang/kosong/rusak/kolom kurang/quote, data aktif utuh\n";
}

static void testIncompleteAndDuplicateCsv() {
    const std::string inc="/tmp/k04_incomplete.csv";
    { std::ofstream out(inc); out << header(); out << "I1,,100,80,10,100,1,DATA_INCOMPLETE,SYNTHETIC,42\n"; }
    LoadResult r=loadCsvToList(inc);
    assert(r.error.empty() && r.loaded==1);
    assert(r.head->data.status==Status::DATA_INCOMPLETE);
    clearList(r.head);

    const std::string dup="/tmp/k04_dup2.csv";
    { std::ofstream out(dup); out << header();
      out << "D1,N1,100,80,10,100,1,VALID,SYNTHETIC,42\n";
      out << "D1,N2,100,80,10,100,1,VALID,SYNTHETIC,42\n"; }
    LoadResult d=loadCsvToList(dup);
    assert(!d.error.empty() && d.head==nullptr && d.loaded==0);

    std::remove(inc.c_str()); std::remove(dup.c_str());
    std::cout << "[PASS] CSV DATA_INCOMPLETE terbaca + duplikat ditolak tanpa partial load\n";
}

static void testSaveReport() {
    const std::string path="/tmp/k04_report.csv";
    Node* head=nullptr;
    Candidate a; a.id="A1"; a.nama="Satu"; a.volumeTersedia=100; a.indeksKualitas=80; a.kontinuitas=10;
    a.kebutuhan=200; a.jarak=1; a.status=Status::VALID;
    Candidate b; b.id="B1"; b.nama=""; b.volumeTersedia=100; b.indeksKualitas=80; b.kontinuitas=10;
    b.kebutuhan=200; b.jarak=1; b=validateCandidate(b);
    head=insertBack(head,a); head=insertBack(head,b);
    calculateScores(head);

    std::string err;
    assert(saveReport(path,head,err));
    std::ifstream in(path);
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    assert(content.find("S = 0.50*M1 + 0.50*M2") != std::string::npos);
    assert(content.find("A1") != std::string::npos);
    assert(content.find("DATA_INCOMPLETE") != std::string::npos);
    in.close();
    std::remove(path.c_str());
    clearList(head);
    std::cout << "[PASS] laporan ranking + alasan non-VALID tersimpan\n";
}

int main() {
    std::cout << "== Test Stack & File Handling K04 ==\n";
    testStackLifo();
    testStackOverflow();
    testCsvRoundTripCompare();
    testTransactionalErrors();
    testIncompleteAndDuplicateCsv();
    testSaveReport();
    std::cout << "ALL STACK/FILE TESTS PASSED\n";
    return 0;
}
